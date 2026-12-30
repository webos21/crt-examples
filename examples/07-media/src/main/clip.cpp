#include "clip.h"

#include <filesystem>

std::string fixture_path(const char* executable) {
    // CRT-CLI places both targets under the project's out/native directory.
    auto output = std::filesystem::path(executable).parent_path();
    return (output / "../../assets/signal.mp4").lexically_normal().string();
}

crtmedia_result Clip::open(const char* path) {
    crtmedia_demuxer* reader = nullptr;
    const auto result = crtmedia_demuxer_open(path, &reader);
    reader_.reset(reader);
    return result;
}

ReadStatus Clip::next(VideoFrame& frame) {
    for (;;) {
        crtmedia_frame decoded{};
        crtmedia_read_status status{};
        uint32_t stream = 0;
        if (crtmedia_demuxer_read(reader_.get(), &status, &stream, &decoded, nullptr) != CRTMEDIA_OK) {
            return ReadStatus::error;
        }
        if (status == CRTMEDIA_READ_EOF) return ReadStatus::end;
        if (status != CRTMEDIA_READ_VIDEO_FRAME) continue;

        const std::unique_ptr<crtmedia_frame, decltype(&crtmedia_frame_release)>
            ownership(&decoded, crtmedia_frame_release);
        if (decoded.width == 0 || decoded.height == 0 || decoded.width > 4096 ||
            decoded.height > 4096 || decoded.timestamp_us == CRTMEDIA_FRAME_TIMESTAMP_NONE) {
            return ReadStatus::error;
        }

        frame.width = decoded.width;
        frame.height = decoded.height;
        frame.pts = decoded.timestamp_us;
        const uint32_t stride = frame.width * 4;
        frame.rgba.resize(static_cast<size_t>(stride) * frame.height);
        crtmedia_frame rgba{};
        rgba.format = CRTMEDIA_PIXEL_FORMAT_RGBA8888;
        rgba.width = frame.width;
        rgba.height = frame.height;
        rgba.plane_count = 1;
        rgba.planes[0] = {frame.rgba.data(), stride, frame.width, frame.height};
        return crtmedia_frame_convert_to_rgba(&decoded, &rgba) == CRTMEDIA_OK
                   ? ReadStatus::frame : ReadStatus::error;
    }
}
