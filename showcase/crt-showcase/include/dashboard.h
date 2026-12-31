#ifndef CRT_EXAMPLES_SHOWCASE_DASHBOARD_H
#define CRT_EXAMPLES_SHOWCASE_DASHBOARD_H

#include <crtui/crtgfx.h>
#include <crtui/skia.h>

enum class Command { none, toggle, restart };

struct DashboardLayout {
    crtui_rect art{};
    crtui_rect video{};
    crtui_rect page{};
    crtui_rect pause{};
    crtui_rect restart{};
};

class Dashboard {
public:
    Dashboard() = default;
    Dashboard(const Dashboard&) = delete;
    Dashboard& operator=(const Dashboard&) = delete;
    ~Dashboard();

    bool create(int width, int height);
    bool resize(int width, int height);
    bool input(const crtgfx_event& event);
    bool set_playback(bool paused, bool finished, bool streaming);
    Command take_command();
    crtui_result compose(SkSurface& surface, const crtui_skia_surface_provider& provider) const;
    const DashboardLayout& layout() const { return layout_; }
    crtui_widget art_view() const { return art_; }
    crtui_widget media_view() const { return media_; }
    crtui_widget web_view() const { return web_; }

private:
    static int on_control(crtui_widget current, const crtui_event* event, void* user);

    crtui_context* context_ = nullptr;
    crtui_window window_{};
    crtui_widget backdrop_{}, title_{}, subtitle_{}, art_{}, media_label_{}, web_label_{};
    crtui_widget media_{}, web_{}, pause_{}, restart_{}, status_{};
    crtui_crtgfx_state input_{};
    DashboardLayout layout_{};
    Command command_ = Command::none;
};

void draw_artwork(SkSurface& surface);

#endif
