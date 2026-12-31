#ifndef CRT_EXAMPLES_MEDIA_CLIP_H
#define CRT_EXAMPLES_MEDIA_CLIP_H

#include <crtmedia/demux.h>

#include <memory>
#include <string>
#include <vector>

std::string fixture_path(const char* executable);

struct VideoFrame {
    uint32_t width = 0;
    uint32_t height = 0;
    int64_t pts = 0;
    std::vector<unsigned char> rgba;
};

enum class ReadStatus { frame, end, error };

class Clip {
public:
    crtmedia_result open(const char* path);
    ReadStatus next(VideoFrame& frame);

private:
    std::unique_ptr<crtmedia_demuxer, decltype(&crtmedia_demuxer_close)>
        reader_{nullptr, crtmedia_demuxer_close};
};

bool verify_fixture(const char* executable);

#endif
