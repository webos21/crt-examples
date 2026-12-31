#include "clip.h"

#include <crtmedia/player.h>
#include <crtgfx/skia.h>
#include "include/core/SkCanvas.h"
#include "include/core/SkImage.h"
#include "include/core/SkPixmap.h"

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <utility>

namespace {

int fail(const char* message) {
    std::fprintf(stderr, "media: %s\n", message);
    return EXIT_FAILURE;
}

bool draw_video(const crtgfx_framebuffer& target, const VideoFrame& video) {
    const auto surface = crtgfx_skia_make_raster_surface(&target);
    const auto info = SkImageInfo::Make(video.width, video.height, kRGBA_8888_SkColorType, kOpaque_SkAlphaType);
    const auto image = SkImages::RasterFromPixmapCopy(SkPixmap(info, video.rgba.data(), video.width * 4));
    if (!surface || !image) return false;

    const float scale = std::min(static_cast<float>(target.width) / video.width,
                                 static_cast<float>(target.height) / video.height);
    const float w = video.width * scale;
    const float h = video.height * scale;
    auto* canvas = surface->getCanvas();
    canvas->clear(0xff101a2b);
    canvas->drawImageRect(image, SkRect::MakeXYWH((target.width - w) / 2, (target.height - h) / 2, w, h),
                          SkSamplingOptions(SkFilterMode::kLinear));
    return true;
}

}  // namespace

int main(int argc, char** argv) {
    if (argc == 2 && std::strcmp(argv[1], "--smoke") == 0) {
        if (!verify_fixture(argv[0])) return EXIT_FAILURE;
        std::puts("media: 48 fixture frames decoded to EOF");
        return EXIT_SUCCESS;
    }
    if (argc > 2) return fail("usage: media [--smoke | local-video.mp4]");
    Clip clip;
    const std::string path = argc == 2 ? argv[1] : fixture_path(argv[0]);
    if (clip.open(path.c_str()) != CRTMEDIA_OK) {
        std::fprintf(stderr, "media: could not open local H.264 video %s\n", path.c_str());
        return EXIT_FAILURE;
    }
    VideoFrame pending;
    if (clip.next(pending) != ReadStatus::frame) return fail("decode first frame failed");
    const auto start_pts = pending.pts;

    crtgfx_window* native_window = nullptr;
    const crtgfx_window_desc desc{"CRT Local Video", 640, 360, 0};
    if (crtgfx_window_create(&desc, &native_window) != CRTGFX_OK) return fail("create window failed");
    const std::unique_ptr<crtgfx_window, decltype(&crtgfx_window_destroy)>
        window(native_window, crtgfx_window_destroy);

    crtmedia_player* native_player = nullptr;
    if (crtmedia_player_create(&native_player) != CRTMEDIA_OK) return fail("create playback clock failed");
    const std::unique_ptr<crtmedia_player, decltype(&crtmedia_player_release)>
        player(native_player, crtmedia_player_release);
    if (crtgfx_window_show(window.get()) != CRTGFX_OK ||
        crtmedia_player_play(player.get()) != CRTMEDIA_OK) return fail("start playback failed");

    VideoFrame displayed;
    bool eof = false;
    bool reported_eof = false;
    unsigned presented = 0;
    unsigned dropped = 0;
    while (!crtgfx_window_should_close(window.get())) {
        if (crtgfx_window_pump_events(12) < 0) return fail("pump window events failed");
        bool redraw = false;
        for (;;) {
            crtgfx_event event{};
            if (crtgfx_window_poll_event(window.get(), &event) != CRTGFX_OK) return fail("read window event failed");
            if (event.type == CRTGFX_EVENT_NONE) break;
            if (event.type == CRTGFX_EVENT_EXPOSE || event.type == CRTGFX_EVENT_RESIZE) redraw = true;
        }
        if (crtgfx_window_should_close(window.get())) break;

        if (!eof) {
            crtmedia_player_video_action action{};
            int64_t wait_us = 0;
            if (crtmedia_player_plan_video_frame(player.get(), pending.pts - start_pts, &action, &wait_us) != CRTMEDIA_OK) {
                return fail("schedule video frame failed");
            }
            if (action != CRTMEDIA_PLAYER_VIDEO_WAIT) {
                if (action == CRTMEDIA_PLAYER_VIDEO_PRESENT_NOW || displayed.rgba.empty()) {
                    std::swap(displayed, pending);
                    ++presented;
                    redraw = true;
                } else {
                    ++dropped;
                }
                const auto next = clip.next(pending);
                if (next == ReadStatus::error) return fail("decode or convert video frame failed");
                eof = next == ReadStatus::end;
            }
        }

        if (redraw && !displayed.rgba.empty()) {
            crtgfx_framebuffer target{};
            if (crtgfx_window_begin_frame(window.get(), &target) != CRTGFX_OK) return fail("begin video frame failed");
            const bool drawn = draw_video(target, displayed);
            if (crtgfx_window_end_frame(window.get()) != CRTGFX_OK || !drawn) return fail("present video frame failed");
        }
        if (eof && !reported_eof) {
            std::printf("media: end of file, presented=%u dropped=%u\n", presented, dropped);
            std::fflush(stdout);
            reported_eof = true;
        }
    }
    std::puts("media: window closed");
    return EXIT_SUCCESS;
}
