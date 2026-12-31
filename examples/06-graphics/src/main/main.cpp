#include "scene.h"

#include <crtgfx/skia.h>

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
        if (!verify_scene()) return EXIT_FAILURE;
        std::puts("graphics: raster scene verified");
        return EXIT_SUCCESS;
    }
    if (argc != 1) {
        std::fputs("Usage: graphics [--smoke]\n", stderr);
        return EXIT_FAILURE;
    }
    const crtgfx_window_desc desc{"CRT Graphics", 640, 360, CRTGFX_WINDOW_GPU_PRESENTATION};
    crtgfx_window* native = nullptr;
    int result = crtgfx_window_create(&desc, &native);
    if (result != CRTGFX_OK) return fail("Create window", result);
    const std::unique_ptr<crtgfx_window, decltype(&crtgfx_window_destroy)>
        window(native, crtgfx_window_destroy);

    crtgfx_gpu_capabilities capabilities{};
    result = crtgfx_gpu_query_capabilities(&capabilities);
    if (result != CRTGFX_OK) return fail("Query GPU", result);

    crtgfx_gpu_device* native_device = nullptr;
    result = crtgfx_gpu_device_create(0, &native_device);
    if (result != CRTGFX_OK) return fail("Create GPU device", result);
    const std::unique_ptr<crtgfx_gpu_device, decltype(&crtgfx_gpu_device_release)>
        device(native_device, crtgfx_gpu_device_release);
    const auto context = crtgfx_skia_make_gpu_context(device.get());
    if (!context) return fail("Create Skia GPU context", CRTGFX_ERROR_HOST);

    crtgfx_gpu_surface* native_surface = nullptr;
    result = crtgfx_gpu_surface_create(device.get(), window.get(), &native_surface);
    if (result != CRTGFX_OK) return fail("Create GPU surface", result);
    const std::unique_ptr<crtgfx_gpu_surface, decltype(&crtgfx_gpu_surface_release)>
        surface(native_surface, crtgfx_gpu_surface_release);

    result = crtgfx_window_show(window.get());
    if (result != CRTGFX_OK) return fail("Show window", result);

    bool needs_frame = true;
    while (!crtgfx_window_should_close(window.get())) {
        result = crtgfx_window_pump_events(16);
        if (result < 0) return fail("Pump window events", result);

        crtgfx_event event{};
        uint32_t resize_width = 0;
        uint32_t resize_height = 0;
        for (;;) {
            result = crtgfx_window_poll_event(window.get(), &event);
            if (result != CRTGFX_OK) return fail("Read window event", result);
            if (event.type == CRTGFX_EVENT_NONE) break;
            if (event.type == CRTGFX_EVENT_CLOSE_REQUESTED) {
                std::puts("graphics: window closed");
                return EXIT_SUCCESS;
            }
            if (event.type == CRTGFX_EVENT_RESIZE) {
                resize_width = event.data.resize.width;
                resize_height = event.data.resize.height;
            }
            if (event.type == CRTGFX_EVENT_EXPOSE) needs_frame = true;
        }

        if (resize_width && resize_height) {
            result = crtgfx_gpu_surface_resize(surface.get(), resize_width, resize_height);
            if (result != CRTGFX_OK) return fail("Resize GPU surface", result);
            needs_frame = true;
        }
        if (!needs_frame) continue;

        result = crtgfx_gpu_surface_acquire(surface.get(), 1000000);
        if (result == CRTGFX_ERROR_TIMEOUT) continue;
        if (result != CRTGFX_OK) return fail("Acquire GPU frame", result);

        const auto frame = crtgfx_skia_wrap_gpu_surface(context.get(), surface.get());
        if (!frame) return fail("Wrap GPU frame", CRTGFX_ERROR_HOST);
        draw_scene(*frame->getCanvas(), frame->width(), frame->height());
        result = crtgfx_skia_gpu_surface_present(context.get(), frame.get(), surface.get());
        if (result != CRTGFX_OK) return fail("Present Skia frame", result);
        std::printf("graphics: presented %dx%d (GPU backend %d)\n",
                    frame->width(), frame->height(), static_cast<int>(capabilities.backend));
        std::fflush(stdout);
        needs_frame = false;
    }
    std::puts("graphics: window closed");
    return EXIT_SUCCESS;
}
