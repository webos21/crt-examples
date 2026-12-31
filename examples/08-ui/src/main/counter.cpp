#include "counter.h"

#include <cstdio>
#include <vector>

namespace {

bool add_text(crtui_context* context, crtui_window window, const char* text,
              int y, crtui_widget& widget) {
    return crtui_text_create(context, window, text, &widget) == CRTUI_OK &&
           crtui_widget_set_bounds(context, widget, 32, y, 340, 30) == CRTUI_OK;
}

}  // namespace

Counter::~Counter() {
    if (context_) crtui_context_destroy(context_);
}

bool Counter::initialize(int width, int height) {
    crtui_widget heading{};
    crtui_widget button{};
    crtui_widget hint{};
    return crtui_context_create(&context_) == CRTUI_OK &&
           crtui_window_create(context_, &window_) == CRTUI_OK &&
           crtui_window_set_size(context_, window_, width, height, 1.0f) == CRTUI_OK &&
           add_text(context_, window_, "Activation counter", 24, heading) &&
           add_text(context_, window_, "Count: 0", 68, label_) &&
           crtui_button_create(context_, window_, "Add one", &button) == CRTUI_OK &&
           crtui_widget_set_bounds(context_, button, 32, 116, 160, 44) == CRTUI_OK &&
           crtui_widget_set_callback(context_, button, activate, this) == CRTUI_OK &&
           add_text(context_, window_, "Click Add one or press Enter.", 178, hint) &&
           crtui_widget_focus(context_, button) == CRTUI_OK;
}

int Counter::activate(crtui_widget, const crtui_event* event, void* user) {
    if (event->type != CRTUI_EVENT_ACTIVATE) return CRTUI_EVENT_IGNORED;

    auto& counter = *static_cast<Counter*>(user);
    char label[32];
    std::snprintf(label, sizeof(label), "Count: %u", counter.count_ + 1);
    counter.callback_result_ = crtui_widget_set_text(counter.context_, counter.label_, label);
    if (counter.callback_result_ == CRTUI_OK) ++counter.count_;
    return CRTUI_EVENT_HANDLED;
}

crtui_result Counter::handle(const crtgfx_event& event) {
    const auto result = crtui_window_handle_crtgfx_event(context_, window_, &input_, &event);
    return result == CRTUI_OK ? callback_result_ : result;
}

crtui_result Counter::render(const crtgfx_framebuffer& frame) {
    int32_t width = 0;
    int32_t height = 0;
    float scale = 1.0f;
    auto result = crtui_window_get_size(context_, window_, &width, &height, &scale);
    if (result != CRTUI_OK) return result;

    const auto frame_width = static_cast<int32_t>(frame.width);
    const auto frame_height = static_cast<int32_t>(frame.height);
    if (width != frame_width || height != frame_height) {
        result = crtui_window_set_size(context_, window_, frame_width, frame_height, scale);
        if (result != CRTUI_OK) return result;
    }
    return crtui_window_render(context_, window_, frame.pixels, frame.stride,
                               frame_width, frame_height);
}

bool verify_counter() {
    constexpr uint32_t width = 420;
    constexpr uint32_t height = 236;
    Counter counter;
    if (!counter.initialize(width, height)) return false;

    std::vector<unsigned char> pixels(width * height * 4);
    crtgfx_framebuffer frame{};
    frame.width = width;
    frame.height = height;
    frame.stride = width * 4;
    frame.pixels = pixels.data();
    frame.format = CRTGFX_PIXEL_FORMAT_BGRA8888_PREMULTIPLIED;
    if (counter.render(frame) != CRTUI_OK || pixels[3] != 255) return false;
    const auto before = pixels;

    crtgfx_event pointer{};
    pointer.type = CRTGFX_EVENT_POINTER_BUTTON_DOWN;
    pointer.data.pointer_button = {CRTGFX_POINTER_BUTTON_LEFT, 100, 138};
    if (counter.handle(pointer) != CRTUI_OK || counter.count() != 0) return false;
    pointer.type = CRTGFX_EVENT_POINTER_BUTTON_UP;
    if (counter.handle(pointer) != CRTUI_OK || counter.count() != 1) return false;

    crtgfx_event key{};
    key.type = CRTGFX_EVENT_KEY_DOWN;
    key.data.key.keycode = 28;  // Enter in crtgfx's evdev keycode convention.
    if (counter.handle(key) != CRTUI_OK || counter.count() != 2) return false;
    key.type = CRTGFX_EVENT_KEY_UP;
    if (counter.handle(key) != CRTUI_OK || counter.count() != 2) return false;

    if (counter.render(frame) != CRTUI_OK) return false;
    for (uint32_t y = 68; y < 98; ++y) {
        for (uint32_t x = 32; x < 372; ++x) {
            const auto byte = y * frame.stride + x * 4;
            if (pixels[byte] != before[byte]) return true;
        }
    }
    std::fputs("Counter label did not repaint\n", stderr);
    return false;
}
