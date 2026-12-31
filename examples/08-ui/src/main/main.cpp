#include "counter.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <memory>

namespace {

int fail(const char* action, int result) {
    std::fprintf(stderr, "%s failed (%d)\n", action, result);
    return EXIT_FAILURE;
}

}  // namespace

int main(int argc, char** argv) {
    if (argc == 2 && std::strcmp(argv[1], "--smoke") == 0) {
        if (!verify_counter()) return EXIT_FAILURE;
        std::puts("ui: pointer, keyboard and repaint verified");
        return EXIT_SUCCESS;
    }
    if (argc != 1) {
        std::fputs("Usage: ui [--smoke]\n", stderr);
        return EXIT_FAILURE;
    }
    const crtgfx_window_desc desc{"CRT UI Counter", 420, 236, 0};
    crtgfx_window* native = nullptr;
    int result = crtgfx_window_create(&desc, &native);
    if (result != CRTGFX_OK) return fail("Create window", result);
    const std::unique_ptr<crtgfx_window, decltype(&crtgfx_window_destroy)>
        window(native, crtgfx_window_destroy);

    Counter counter;
    if (!counter.initialize(desc.width, desc.height)) {
        std::fputs("Initialize counter failed\n", stderr);
        return EXIT_FAILURE;
    }
    result = crtgfx_window_show(window.get());
    if (result != CRTGFX_OK) return fail("Show window", result);

    bool needs_frame = true;
    while (!crtgfx_window_should_close(window.get())) {
        result = crtgfx_window_pump_events(16);
        if (result < 0) return fail("Pump window events", result);

        crtgfx_event event{};
        for (;;) {
            result = crtgfx_window_poll_event(window.get(), &event);
            if (result != CRTGFX_OK) return fail("Read window event", result);
            if (event.type == CRTGFX_EVENT_NONE) break;
            if (event.type == CRTGFX_EVENT_CLOSE_REQUESTED) {
                std::puts("ui: window closed");
                return EXIT_SUCCESS;
            }
            if (event.type == CRTGFX_EVENT_FRAME_COMPLETE) continue;

            result = counter.handle(event);
            if (result != CRTUI_OK) return fail("Handle UI event", result);
            needs_frame = true;
        }
        if (!needs_frame) continue;

        crtgfx_framebuffer frame{};
        result = crtgfx_window_begin_frame(window.get(), &frame);
        if (result != CRTGFX_OK) return fail("Begin window frame", result);
        const auto rendered = counter.render(frame);
        result = crtgfx_window_end_frame(window.get());
        if (rendered != CRTUI_OK) return fail("Render counter", rendered);
        if (result != CRTGFX_OK) return fail("Present counter", result);
        std::printf("ui: presented %ux%u, count=%u\n", frame.width, frame.height, counter.count());
        std::fflush(stdout);
        needs_frame = false;
    }
    std::puts("ui: window closed");
    return EXIT_SUCCESS;
}
