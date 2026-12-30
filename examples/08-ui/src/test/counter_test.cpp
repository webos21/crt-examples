#include "counter.h"

#include <cstdio>
#include <cstdlib>
#include <vector>

int main() {
    constexpr uint32_t width = 420;
    constexpr uint32_t height = 236;
    Counter counter;
    if (!counter.initialize(width, height)) return EXIT_FAILURE;

    std::vector<unsigned char> pixels(width * height * 4);
    crtgfx_framebuffer frame{};
    frame.width = width;
    frame.height = height;
    frame.stride = width * 4;
    frame.pixels = pixels.data();
    frame.format = CRTGFX_PIXEL_FORMAT_BGRA8888_PREMULTIPLIED;
    if (counter.render(frame) != CRTUI_OK || pixels[3] != 255) return EXIT_FAILURE;
    const auto before = pixels;

    crtgfx_event pointer{};
    pointer.type = CRTGFX_EVENT_POINTER_BUTTON_DOWN;
    pointer.data.pointer_button = {CRTGFX_POINTER_BUTTON_LEFT, 100, 138};
    if (counter.handle(pointer) != CRTUI_OK || counter.count() != 0) return EXIT_FAILURE;
    pointer.type = CRTGFX_EVENT_POINTER_BUTTON_UP;
    if (counter.handle(pointer) != CRTUI_OK || counter.count() != 1) return EXIT_FAILURE;

    crtgfx_event key{};
    key.type = CRTGFX_EVENT_KEY_DOWN;
    key.data.key.keycode = 28;  // Enter in crtgfx's evdev keycode convention.
    if (counter.handle(key) != CRTUI_OK || counter.count() != 2) return EXIT_FAILURE;
    key.type = CRTGFX_EVENT_KEY_UP;
    if (counter.handle(key) != CRTUI_OK || counter.count() != 2) return EXIT_FAILURE;

    if (counter.render(frame) != CRTUI_OK) return EXIT_FAILURE;
    for (uint32_t y = 68; y < 98; ++y) {
        for (uint32_t x = 32; x < 372; ++x) {
            const auto byte = y * frame.stride + x * 4;
            if (pixels[byte] != before[byte]) return EXIT_SUCCESS;
        }
    }
    std::fputs("Counter label did not repaint\n", stderr);
    return EXIT_FAILURE;
}
