#include "scene.h"

#include "include/core/SkCanvas.h"
#include "include/core/SkPaint.h"
#include "include/core/SkPixmap.h"
#include "include/core/SkSurface.h"

#include <algorithm>
#include <cstdio>

void draw_scene(SkCanvas& canvas, int width, int height) {
    const float scale = std::min(width / 640.0f, height / 360.0f);
    canvas.clear(0xff10192a);
    canvas.save();
    canvas.translate((width - 640 * scale) / 2, (height - 360 * scale) / 2);
    canvas.scale(scale, scale);

    SkPaint paint;
    paint.setAntiAlias(true);
    paint.setColor(0xff20344c);
    canvas.drawRoundRect(SkRect::MakeLTRB(44, 42, 596, 318), 24, 24, paint);

    paint.setColor(0xff628dff);
    canvas.drawCircle(201, 178, 72, paint);
    paint.setColor(0xff59e4bf);
    canvas.drawCircle(221, 156, 26, paint);

    canvas.drawRoundRect(SkRect::MakeLTRB(314, 108, 544, 134), 13, 13, paint);
    paint.setColor(0xffb7bbff);
    canvas.drawRoundRect(SkRect::MakeLTRB(314, 166, 490, 192), 13, 13, paint);
    paint.setColor(0xfff7bd78);
    canvas.drawRoundRect(SkRect::MakeLTRB(314, 224, 432, 250), 13, 13, paint);
    canvas.restore();
}

bool verify_scene() {
    const auto surface = SkSurfaces::Raster(SkImageInfo::MakeN32Premul(640, 360));
    if (!surface) return false;
    draw_scene(*surface->getCanvas(), 640, 360);

    SkPixmap pixels;
    if (!surface->peekPixels(&pixels) ||
        pixels.getColor(0, 0) != 0xff10192a ||
        pixels.getColor(175, 182) != 0xff628dff ||
        pixels.getColor(221, 156) != 0xff59e4bf ||
        pixels.getColor(370, 235) != 0xfff7bd78) {
        std::fputs("Unexpected pixels in the Skia reference scene\n", stderr);
        return false;
    }
    return true;
}
