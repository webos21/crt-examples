#include "dashboard.h"

#include "include/core/SkCanvas.h"
#include "include/core/SkPaint.h"

#include <algorithm>
#include <cstdio>
#include <utility>

namespace {

bool text(crtui_context* context, crtui_window window, crtui_widget& widget,
          const char* label, crtui_font font, uint32_t color) {
    crtui_style style{};
    style.mask = CRTUI_STYLE_FOREGROUND | CRTUI_STYLE_FONT;
    style.foreground_rgb = color;
    style.font = font;
    return crtui_text_create(context, window, label, &widget) == CRTUI_OK &&
           crtui_widget_set_style(context, widget, &style) == CRTUI_OK;
}

bool bounds(crtui_context* context, crtui_widget widget, const crtui_rect& rect) {
    return crtui_widget_set_bounds(context, widget, rect.x, rect.y, rect.width, rect.height) == CRTUI_OK;
}

}  // namespace

Dashboard::~Dashboard() {
    if (context_) crtui_context_destroy(context_);
}

bool Dashboard::create(int width, int height) {
    if (crtui_context_create(&context_) != CRTUI_OK ||
        crtui_window_create(context_, &window_) != CRTUI_OK) return false;

    crtui_style background{};
    background.mask = CRTUI_STYLE_BACKGROUND;
    background.background_rgb = 0x101e2d;
    return crtui_container_create(context_, window_, &backdrop_) == CRTUI_OK &&
           crtui_widget_set_style(context_, backdrop_, &background) == CRTUI_OK &&
           text(context_, window_, title_, "CRT Showcase", CRTUI_FONT_LARGE, 0xf1fafc) &&
           text(context_, window_, subtitle_, "Graphics, native controls, video and web in one window", CRTUI_FONT_DEFAULT, 0xaac6d7) &&
           text(context_, window_, media_label_, "MediaView", CRTUI_FONT_LARGE, 0xf1fafc) &&
           text(context_, window_, web_label_, "WebView", CRTUI_FONT_LARGE, 0xf1fafc) &&
           text(context_, window_, status_, "", CRTUI_FONT_DEFAULT, 0x81e6bc) &&
           crtui_surface_view_create(context_, window_, &art_) == CRTUI_OK &&
           crtui_media_view_create(context_, window_, &media_) == CRTUI_OK &&
           crtui_surface_view_create(context_, window_, &web_) == CRTUI_OK &&
           crtui_button_create(context_, window_, "Pause", &pause_) == CRTUI_OK &&
           crtui_button_create(context_, window_, "Restart", &restart_) == CRTUI_OK &&
           crtui_widget_set_callback(context_, pause_, on_control, this) == CRTUI_OK &&
           crtui_widget_set_callback(context_, restart_, on_control, this) == CRTUI_OK &&
           resize(width, height) && crtui_widget_focus(context_, pause_) == CRTUI_OK;
}

bool Dashboard::resize(int width, int height) {
    const int inner = std::max(1, width - 64);
    const int column = std::max(1, (inner - 20) / 2);
    const int panel_height = std::max(1, std::min(column * 9 / 16, height - 328));
    const int right = 52 + column;
    const int controls = 250 + panel_height + 20;
    layout_.art = {32, 90, inner, 104};
    layout_.video = {32, 250, column, panel_height};
    layout_.page = {right, 250, column, panel_height};
    layout_.pause = {32, controls, 108, 38};
    layout_.restart = {152, controls, 108, 38};

    return crtui_window_set_size(context_, window_, width, height, 1.0f) == CRTUI_OK &&
           bounds(context_, backdrop_, {0, 0, width, height}) &&
           bounds(context_, title_, {32, 20, inner, 26}) &&
           bounds(context_, subtitle_, {32, 49, inner, 24}) &&
           bounds(context_, media_label_, {32, 212, column, 28}) &&
           bounds(context_, web_label_, {right, 212, column, 28}) &&
           bounds(context_, art_, layout_.art) && bounds(context_, media_, layout_.video) &&
           bounds(context_, web_, layout_.page) && bounds(context_, pause_, layout_.pause) &&
           bounds(context_, restart_, layout_.restart) &&
           bounds(context_, status_, {280, controls + 5, std::max(1, inner - 248), 26});
}

bool Dashboard::input(const crtgfx_event& event) {
    return crtui_window_handle_crtgfx_event(context_, window_, &input_, &event) == CRTUI_OK;
}

bool Dashboard::set_playback(bool paused, bool finished, bool streaming) {
    const char* state = finished ? "Finished" : paused ? "Paused" : "Playing";
    const char* source = streaming ? "HTTP stream" : "Bundled video";
    char label[64];
    std::snprintf(label, sizeof(label), "%s / %s", state, source);
    return crtui_widget_set_text(context_, status_, label) == CRTUI_OK &&
           crtui_widget_set_text(context_, pause_, finished ? "Replay" : paused ? "Resume" : "Pause") == CRTUI_OK;
}

Command Dashboard::take_command() {
    return std::exchange(command_, Command::none);
}

int Dashboard::on_control(crtui_widget current, const crtui_event* event, void* user) {
    if (event->type != CRTUI_EVENT_ACTIVATE) return CRTUI_EVENT_IGNORED;
    auto& dashboard = *static_cast<Dashboard*>(user);
    dashboard.command_ = current == dashboard.pause_ ? Command::toggle : Command::restart;
    return CRTUI_EVENT_HANDLED;
}

crtui_result Dashboard::compose(SkSurface& surface, const crtui_skia_surface_provider& provider) const {
    return crtui_skia_compose(context_, window_, &surface, &provider);
}

void draw_artwork(SkSurface& surface) {
    auto* canvas = surface.getCanvas();
    canvas->clear(0xff1b3854);
    canvas->scale(surface.width() / 800.0f, surface.height() / 104.0f);
    SkPaint paint;
    paint.setAntiAlias(true);
    paint.setColor(0xff244965);
    for (int x = 16; x < 800; x += 32) canvas->drawLine(x, 0, x, 104, paint);
    for (int y = 20; y < 104; y += 20) canvas->drawLine(0, y, 800, y, paint);

    paint.setColor(0xff78ebc2);
    canvas->drawCircle(56, 52, 22, paint);
    paint.setColor(0xff1b3854);
    canvas->drawCircle(56, 52, 10, paint);

    constexpr float samples[] = {60, 60, 67, 35, 44, 24, 72, 51, 56, 37, 62, 62};
    paint.setColor(0xff78ebc2);
    paint.setStrokeWidth(3);
    for (size_t i = 1; i < sizeof(samples) / sizeof(samples[0]); ++i) {
        const float x = 104 + (i - 1) * 57;
        canvas->drawLine(x, samples[i - 1], x + 57, samples[i], paint);
    }
}
