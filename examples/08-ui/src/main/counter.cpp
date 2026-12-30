#include "counter.h"

#include <cstdio>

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
