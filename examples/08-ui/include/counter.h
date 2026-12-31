#ifndef CRT_EXAMPLES_UI_COUNTER_H
#define CRT_EXAMPLES_UI_COUNTER_H

#include <crtui/crtgfx.h>

class Counter {
public:
    Counter() = default;
    ~Counter();
    Counter(const Counter&) = delete;
    Counter& operator=(const Counter&) = delete;

    bool initialize(int width, int height);
    crtui_result handle(const crtgfx_event& event);
    crtui_result render(const crtgfx_framebuffer& frame);
    unsigned count() const { return count_; }

private:
    static int activate(crtui_widget widget, const crtui_event* event, void* user);

    crtui_context* context_ = nullptr;
    crtui_window window_{};
    crtui_widget label_{};
    crtui_crtgfx_state input_{};
    crtui_result callback_result_ = CRTUI_OK;
    unsigned count_ = 0;
};

bool verify_counter();

#endif
