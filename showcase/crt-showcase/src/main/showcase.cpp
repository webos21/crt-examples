#include "showcase.h"

#include "dashboard.h"
#include "playback.h"

#include <crtgfx/skia.h>
#include <crtweb/webview.h>
#include "include/core/SkCanvas.h"
#include "include/core/SkPixmap.h"

#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <memory>
#include <string>
#include <thread>

namespace {

using Clock = std::chrono::steady_clock;
constexpr uint32_t initial_width = 1024;
constexpr uint32_t initial_height = 620;

int fail(const char* message) {
    std::fprintf(stderr, "showcase: %s\n", message);
    return EXIT_FAILURE;
}

class NativeWindow {
public:
    enum class Result { presented, retry, error };

    bool open() {
        crtgfx_window* window = nullptr;
        const crtgfx_window_desc desc{"CRT Showcase", initial_width, initial_height, CRTGFX_WINDOW_GPU_PRESENTATION};
        if (crtgfx_window_create(&desc, &window) != CRTGFX_OK) return false;
        window_.reset(window);
        crtgfx_gpu_device* device = nullptr;
        if (crtgfx_gpu_device_create(0, &device) != CRTGFX_OK) return false;
        device_.reset(device);
        context_ = crtgfx_skia_make_gpu_context(device);
        if (!context_) return false;
        crtgfx_gpu_surface* surface = nullptr;
        if (crtgfx_gpu_surface_create(device, window, &surface) != CRTGFX_OK) return false;
        surface_.reset(surface);
        return crtgfx_window_show(window) == CRTGFX_OK;
    }

    crtgfx_window* get() const { return window_.get(); }

    bool resize(uint32_t width, uint32_t height) {
        return crtgfx_gpu_surface_resize(surface_.get(), width, height) == CRTGFX_OK;
    }

    sk_sp<SkSurface> buffer(uint32_t width, uint32_t height) const {
        if (context_) return crtgfx_skia_make_gpu_offscreen_surface(context_.get(), width, height);
        return SkSurfaces::Raster(SkImageInfo::MakeN32Premul(width, height));
    }

    Result present(SkSurface& logical_surface) {
        const auto acquired = crtgfx_gpu_surface_acquire(surface_.get(), 1000000);
        if (acquired == CRTGFX_ERROR_TIMEOUT) return Result::retry;
        if (acquired != CRTGFX_OK) return Result::error;
        const auto frame = crtgfx_skia_wrap_gpu_surface(context_.get(), surface_.get());
        const auto image = logical_surface.makeImageSnapshot();
        if (!frame || !image) return Result::error;
        frame->getCanvas()->drawImageRect(image, SkRect::MakeWH(frame->width(), frame->height()),
                                         SkSamplingOptions(SkFilterMode::kLinear));
        return crtgfx_skia_gpu_surface_present(context_.get(), frame.get(), surface_.get()) == CRTGFX_OK
                   ? Result::presented : Result::error;
    }

private:
    std::unique_ptr<crtgfx_window, decltype(&crtgfx_window_destroy)> window_{nullptr, crtgfx_window_destroy};
    std::unique_ptr<crtgfx_gpu_device, decltype(&crtgfx_gpu_device_release)> device_{nullptr, crtgfx_gpu_device_release};
    sk_sp<GrDirectContext> context_;
    std::unique_ptr<crtgfx_gpu_surface, decltype(&crtgfx_gpu_surface_release)> surface_{nullptr, crtgfx_gpu_surface_release};
};

struct Layers {
    const Dashboard& dashboard;
    const Playback& video;
    sk_sp<SkImage> artwork;
    sk_sp<SkImage> page;

    static SkImage* acquire(void* user, const crtui_surface_layer* layer) {
        const auto& layers = *static_cast<Layers*>(user);
        if (layer->view == layers.dashboard.art_view()) return SkSafeRef(layers.artwork.get());
        if (layer->view == layers.dashboard.media_view()) return SkSafeRef(layers.video.image());
        if (layer->view == layers.dashboard.web_view()) return SkSafeRef(layers.page.get());
        return nullptr;
    }

    static void release(void*, const crtui_surface_layer*, SkImage* image) { image->unref(); }
};

sk_sp<SkImage> copy_web_frame(crtweb::WebView& web) {
    auto provider = web.surface_provider();
    auto* image = provider.acquire(provider.user, nullptr);
    if (!image) return nullptr;
    // Uploads to the GPU may outlive the borrowed Web worker buffer.
    SkPixmap pixels;
    auto copy = image->peekPixels(&pixels) ? SkImages::RasterFromPixmapCopy(pixels) : nullptr;
    provider.release(provider.user, nullptr, image);
    return copy;
}

bool page_has_background(const SkImage& image) {
    SkPixmap pixels;
    return image.peekPixels(&pixels) && pixels.width() > 8 && pixels.height() > 8 &&
           pixels.getColor(8, 8) == 0xff143648;
}

bool dispatch_control(Dashboard& dashboard, Playback& video, bool streaming) {
    const auto command = dashboard.take_command();
    if (command == Command::none) return true;
    const bool ok = command == Command::restart ? video.restart() : video.toggle_pause();
    if (!ok || !dashboard.set_playback(video.paused(), video.finished(), streaming)) return false;
    std::printf("showcase: media %s, frame=%d\n", command == Command::restart ? "restarted" :
                video.paused() ? "paused" : "playing", video.frames());
    std::fflush(stdout);
    return true;
}

bool verify_controls(Dashboard& dashboard, Playback& video) {
    const auto button = dashboard.layout().pause;
    crtgfx_event event{};
    event.type = CRTGFX_EVENT_POINTER_BUTTON_DOWN;
    event.data.pointer_button = {CRTGFX_POINTER_BUTTON_LEFT, button.x + button.width / 2.0,
                                 button.y + button.height / 2.0};
    if (!dashboard.input(event)) return false;
    event.type = CRTGFX_EVENT_POINTER_BUTTON_UP;
    if (!dashboard.input(event) || !dispatch_control(dashboard, video, false) || !video.paused()) return false;
    const int paused_frame = video.frames();
    std::this_thread::sleep_for(std::chrono::milliseconds(140));
    bool changed = false;
    if (!video.advance(changed) || changed || video.frames() != paused_frame) return false;

    event = {};
    event.type = CRTGFX_EVENT_KEY_DOWN;
    event.data.key.keycode = 28;  // Enter in crtgfx's evdev keycode convention.
    if (!dashboard.input(event) || !dispatch_control(dashboard, video, false) || video.paused()) return false;
    event.type = CRTGFX_EVENT_KEY_UP;
    if (!dashboard.input(event)) return false;
    const auto deadline = Clock::now() + std::chrono::seconds(1);
    while (video.frames() == paused_frame && Clock::now() < deadline) {
        if (!video.advance(changed)) return false;
        std::this_thread::sleep_for(std::chrono::milliseconds(8));
    }
    return video.frames() > paused_frame;
}

bool verify_layers(SkSurface& surface, const DashboardLayout& layout) {
    SkPixmap pixels;
    if (!surface.peekPixels(&pixels)) return false;
    const auto art = pixels.getColor(layout.art.x + 5, layout.art.y + 5);
    const auto media = pixels.getColor(layout.video.x + 8, layout.video.y + 8);
    const auto web = pixels.getColor(layout.page.x + 5, layout.page.y + 5);
    return pixels.getColor(5, 5) == 0xff101e2d && art == 0xff1b3854 &&
           SkColorGetR(media) < 40 && SkColorGetG(media) >= 32 &&
           SkColorGetB(media) > 52 && web == 0xff143648;
}

}  // namespace

int run_showcase(const char* executable, const char* stream_url, bool headless) {
    const auto assets = (std::filesystem::path(executable).parent_path() / "../../assets").lexically_normal();
    std::ifstream page_file(assets / "index.html");
    const std::string html{std::istreambuf_iterator<char>(page_file), std::istreambuf_iterator<char>()};
    if (html.empty()) return fail("could not read the bundled HTML page");
    const char* host = std::getenv("CRTWEB_HOST");
    if (!host || !*host) return fail("launch through CRT-CLI to select the SDK Web worker");
#if defined(_WIN32)
    const char* worker_path = std::getenv("CRTWEB_WORKER_DLL_SEARCH");
    if (!worker_path || setenv("PATH", worker_path, 1) != 0) return fail("could not set the worker DLL search path");
#endif

    NativeWindow window;
    Dashboard dashboard;
    if (!dashboard.create(initial_width, initial_height)) return fail("create dashboard failed");
    if (!headless && !window.open()) return fail("create the native GPU window failed");
    auto final_surface = window.buffer(initial_width, initial_height);
    auto artwork = window.buffer(800, 104);
    const auto placeholder = window.buffer(1, 1);
    if (!final_surface || !artwork || !placeholder) return fail("allocate Skia surfaces failed");
    draw_artwork(*artwork);
    placeholder->getCanvas()->clear(0xff20334a);

    bool loaded = false;
    bool load_failed = false;
    crtweb::WebView web;
    web.on_load = [&](crtweb::WebView::LoadEvent event, const std::string&, const std::string&) {
        if (event == crtweb::WebView::LoadEvent::Finished) loaded = true;
        if (event == crtweb::WebView::LoadEvent::Failed) load_failed = true;
    };
    web.on_terminated = [&] { load_failed = true; };
    const auto web_bounds = dashboard.layout().page;
    if (!web.launch(host, web_bounds.width, web_bounds.height, nullptr, 30000) || !web.load_html(html)) {
        return fail("launch or load the WebView failed");
    }

    const bool streaming = stream_url != nullptr;
    Playback video(streaming ? stream_url : (assets / "signal.mp4").string(), streaming);
    if (!video.restart() || !dashboard.set_playback(false, false, streaming)) return fail("start the media source failed");
    Layers layers{dashboard, video, artwork->makeImageSnapshot(), placeholder->makeImageSnapshot()};
    const crtui_skia_surface_provider provider{&layers, Layers::acquire, Layers::release};
    const auto deadline = Clock::now() + std::chrono::seconds(30);
    bool ready = false;
    bool redraw = true;
    bool reported_eof = false;
    uint64_t web_serial = 0;
    while (!window.get() || !crtgfx_window_should_close(window.get())) {
        if (window.get()) {
            if (crtgfx_window_pump_events(10) < 0) return fail("pump native events failed");
            for (;;) {
                crtgfx_event event{};
                if (crtgfx_window_poll_event(window.get(), &event) != CRTGFX_OK) return fail("read native event failed");
                if (event.type == CRTGFX_EVENT_NONE) break;
                if (event.type == CRTGFX_EVENT_FRAME_COMPLETE) continue;
                if (event.type == CRTGFX_EVENT_RESIZE) {
                    const auto width = event.data.resize.width;
                    const auto height = event.data.resize.height;
                    if (!width || !height) continue;
                    if (!window.resize(width, height) || !dashboard.resize(width, height)) return fail("resize failed");
                    final_surface = window.buffer(width, height);
                    if (!final_surface) return fail("resize the compositor surface failed");
                    const auto updated = dashboard.layout().page;
                    web.resize(updated.width, updated.height);
                } else if (!dashboard.input(event) || !dispatch_control(dashboard, video, streaming)) {
                    return fail("handle native UI input failed");
                }
                redraw = true;
            }
            if (crtgfx_window_should_close(window.get())) break;
        }

        web.poll(headless ? 12 : 0);
        if (!web.running() || load_failed) return fail("Web worker or page failed");
        if (web.has_frame() && web.frame_serial() != web_serial) {
            layers.page = copy_web_frame(web);
            if (!layers.page) return fail("copy the Web worker frame failed");
            web_serial = web.frame_serial();
            redraw = true;
        }

        bool changed = false;
        if (!video.advance(changed)) return fail("decode a media frame failed");
        redraw |= changed;
        if (video.finished() && !reported_eof) {
            if (!dashboard.set_playback(false, true, streaming)) return fail("update the media status failed");
            std::printf("showcase: media EOF, frames=%d\n", video.frames());
            std::fflush(stdout);
        }
        reported_eof = video.finished();

        if (redraw) {
            if (dashboard.compose(*final_surface, provider) != CRTUI_OK) return fail("compose the dashboard failed");
            if (window.get()) {
                const auto result = window.present(*final_surface);
                if (result == NativeWindow::Result::error) return fail("present the GPU frame failed");
                if (result == NativeWindow::Result::retry) continue;
            }
            web.frame_presented();
            redraw = false;
        }

        if (!ready && web_serial && loaded && web.title() == "Showcase field notes" &&
            page_has_background(*layers.page) && video.frames() >= 2) {
            if (headless && (!verify_layers(*final_surface, dashboard.layout()) || !verify_controls(dashboard, video))) {
                return fail("headless compositing or playback controls failed");
            }
            ready = true;
            std::printf("showcase: graphics, MediaView and WebView composed, source=%s\n", streaming ? "http" : "file");
            std::fflush(stdout);
            if (headless) break;
        }
        if (!ready && Clock::now() >= deadline) return fail("timed out displaying the integrated scene");
    }

    const auto shutdown_start = Clock::now();
    web.shutdown();
    const auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(Clock::now() - shutdown_start);
    if (web.running() || elapsed >= std::chrono::seconds(5)) return fail("the Web worker did not shut down cooperatively");
    std::printf("showcase: Web worker stopped in %lld ms\n", static_cast<long long>(elapsed.count()));
    return ready ? EXIT_SUCCESS : fail("window closed before the integrated scene was ready");
}
