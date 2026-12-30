#include "clip.h"

#include <cstdio>
#include <cstdlib>

int main(int, char** argv) {
    Clip clip;
    const auto path = fixture_path(argv[0]);
    if (clip.open(path.c_str()) != CRTMEDIA_OK) {
        std::fprintf(stderr, "Could not open fixture %s\n", path.c_str());
        return EXIT_FAILURE;
    }
    VideoFrame frame;
    int64_t previous_pts = -1;
    unsigned frames = 0;
    bool first_is_mint = false;
    bool last_is_dark = false;
    for (;;) {
        const auto status = clip.next(frame);
        if (status == ReadStatus::end) break;
        if (status != ReadStatus::frame || frame.width != 320 || frame.height != 180 ||
            frame.pts <= previous_pts) return EXIT_FAILURE;
        const auto* pixel = &frame.rgba[(96 * frame.width + 48) * 4];
        if (frames == 0) first_is_mint = pixel[0] < 130 && pixel[1] > 150 && pixel[2] > 100;
        last_is_dark = pixel[0] < 60 && pixel[1] < 70 && pixel[2] < 90;
        previous_pts = frame.pts;
        ++frames;
    }
    if (frames != 48 || previous_pts < 3900000 || !first_is_mint || !last_is_dark) {
        std::fputs("Unexpected fixture frames, timestamps, or colors\n", stderr);
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
