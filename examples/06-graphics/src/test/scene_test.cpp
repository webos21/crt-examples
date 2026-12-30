#include "scene.h"

#include "include/core/SkPixmap.h"
#include "include/core/SkSurface.h"

#include <cstdio>
#include <cstdlib>

int main() {
    const auto surface = SkSurfaces::Raster(SkImageInfo::MakeN32Premul(640, 360));
    if (!surface) return EXIT_FAILURE;
    draw_scene(*surface->getCanvas(), 640, 360);

    SkPixmap pixels;
    if (!surface->peekPixels(&pixels) ||
        pixels.getColor(0, 0) != 0xff10192a ||
        pixels.getColor(175, 182) != 0xff628dff ||
        pixels.getColor(221, 156) != 0xff59e4bf ||
        pixels.getColor(370, 235) != 0xfff7bd78) {
        std::fputs("Unexpected pixels in the Skia reference scene\n", stderr);
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
