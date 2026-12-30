#include "local_page.h"

#include <crtgfx/skia.h>
#include <crtweb/webview.h>
#include "include/core/SkCanvas.h"

#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <memory>
#include <string>

namespace {

using Clock = std::chrono::steady_clock;

int fail(const char* message) {
    std::fprintf(stderr, "web: %s\n", message);
    return EXIT_FAILURE;
}

bool matches_page(const SkImage& image) {
    unsigned char pixel[4]{};
    const auto rgba = SkImageInfo::Make(1, 1, kRGBA_8888_SkColorType, kPremul_SkAlphaType);
    return image.readPixels(rgba, pixel, sizeof(pixel), 8, 8) &&
           pixel[0] == 0x15 && pixel[1] == 0x35 && pixel[2] == 0x4b && pixel[3] == 255;
}

bool present(crtgfx_window* window, SkImage* image) {
    crtgfx_framebuffer frame{};
    if (crtgfx_window_begin_frame(window, &frame) != CRTGFX_OK) return false;
    auto surface = crtgfx_skia_make_raster_surface(&frame);
    if (surface) {
        const auto rect = SkRect::MakeWH(frame.width, frame.height);
        surface->getCanvas()->drawImageRect(image, rect, SkSamplingOptions(SkFilterMode::kLinear));
    }
    const bool drawn = static_cast<bool>(surface);
    surface.reset();
    return crtgfx_window_end_frame(window) == CRTGFX_OK && drawn;
}

}  // namespace

int run_local_page(const char* executable, bool headless) {
    const char* host = std::getenv("CRTWEB_HOST");
    if (!host || !*host) return fail("launch through CRT-CLI to select the SDK Web worker");
    // Resolve the bundled page relative to CRT-CLI's out/native directory.
    const auto output = std::filesystem::path(executable).parent_path();
    const auto page_path = (output / "../../assets/index.html").lexically_normal();
    std::ifstream file(page_path);
    const std::string html{std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>()};
    if (html.empty()) {
        std::fprintf(stderr, "web: could not read bundled page %s\n", page_path.string().c_str());
        return EXIT_FAILURE;
    }

#if defined(_WIN32)
    // CRT-CLI separates the worker's private DLL search path from the app's.
    const char* worker_path = std::getenv("CRTWEB_WORKER_DLL_SEARCH");
    if (!worker_path || setenv("PATH", worker_path, 1) != 0) return fail("could not set the worker DLL search path");
#endif

    const crtgfx_window_desc desc{"CRT Local WebView", 680, 400, 0};
    crtgfx_window* native_window = nullptr;
    if (!headless && crtgfx_window_create(&desc, &native_window) != CRTGFX_OK) return fail("create window failed");
    const std::unique_ptr<crtgfx_window, decltype(&crtgfx_window_destroy)>
        window(native_window, crtgfx_window_destroy);

    bool loaded = false;
    bool failed = false;
    crtweb::WebView web;
    web.on_load = [&](crtweb::WebView::LoadEvent event, const std::string&, const std::string& message) {
        if (event == crtweb::WebView::LoadEvent::Finished) loaded = true;
        if (event == crtweb::WebView::LoadEvent::Failed) {
            std::fprintf(stderr, "web: page load failed: %s\n", message.c_str());
            failed = true;
        }
    };
    web.on_terminated = [&] { failed = true; };
    if (!web.launch(host, desc.width, desc.height, nullptr, 30000)) return fail("launch Web worker failed");
    if (!web.load_html(html)) return fail("send bundled page to the worker failed");
    if (window && crtgfx_window_show(window.get()) != CRTGFX_OK) return fail("show window failed");

    bool ready = false;
    bool painted = false;
    uint64_t last_frame = 0;
    const auto deadline = Clock::now() + std::chrono::seconds(30);
    while (!window || !crtgfx_window_should_close(window.get())) {
        bool redraw = false;
        if (window) {
            if (crtgfx_window_pump_events(12) < 0) return fail("pump window events failed");
            for (;;) {
                crtgfx_event event{};
                if (crtgfx_window_poll_event(window.get(), &event) != CRTGFX_OK) return fail("read window event failed");
                if (event.type == CRTGFX_EVENT_NONE) break;
                if (event.type == CRTGFX_EVENT_RESIZE && event.data.resize.width && event.data.resize.height) {
                    web.resize(event.data.resize.width, event.data.resize.height);
                    redraw = true;
                }
                if (event.type == CRTGFX_EVENT_EXPOSE) redraw = true;
            }
            if (crtgfx_window_should_close(window.get())) break;
        }

        web.poll(headless ? 16 : 0);
        if (failed || !web.running()) return fail("Web worker stopped before shutdown");
        if (web.has_frame() && (redraw || web.frame_serial() != last_frame)) {
            auto provider = web.surface_provider();
            auto* image = provider.acquire(provider.user, nullptr);
            if (!image) return fail("could not acquire Web frame");
            const bool page_frame = matches_page(*image);
            const bool presented = !window || present(window.get(), image);
            provider.release(provider.user, nullptr, image);
            web.frame_presented();
            if (!presented) return fail("present Web frame failed");
            painted = painted || page_frame;
            last_frame = web.frame_serial();
        }
        if (!ready && loaded && painted && web.title() == "CRT Local Page") {
            ready = true;
            std::puts("web: local page loaded, title and background pixel verified");
            std::fflush(stdout);
            if (headless) break;
        }
        if (!ready && Clock::now() >= deadline) return fail("timed out waiting for the bundled page");
    }

    const auto start_shutdown = Clock::now();
    web.shutdown();
    const auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(Clock::now() - start_shutdown);
    if (web.running() || elapsed >= std::chrono::seconds(5)) return fail("Web worker did not shut down cooperatively");
    std::printf("web: worker shut down in %lld ms\n", static_cast<long long>(elapsed.count()));
    return ready ? EXIT_SUCCESS : fail("window closed before the bundled page rendered");
}
