#include "playback.h"

#include "include/core/SkBitmap.h"

#include <cstring>
#include <utility>

namespace {

sk_sp<SkImage> convert(const crtmedia_frame& frame) {
    if (!frame.width || !frame.height || frame.width > 4096 || frame.height > 4096) return nullptr;
    SkBitmap bitmap;
    if (!bitmap.tryAllocPixels(SkImageInfo::Make(frame.width, frame.height, kRGBA_8888_SkColorType,
                                               kOpaque_SkAlphaType))) return nullptr;
    crtmedia_frame rgba{};
    rgba.format = CRTMEDIA_PIXEL_FORMAT_RGBA8888;
    rgba.width = frame.width;
    rgba.height = frame.height;
    rgba.plane_count = 1;
    rgba.planes[0] = {bitmap.getPixels(), static_cast<uint32_t>(bitmap.rowBytes()), frame.width, frame.height};
    if (crtmedia_frame_convert_to_rgba(&frame, &rgba) != CRTMEDIA_OK) return nullptr;
    bitmap.setImmutable();
    return SkImages::RasterFromBitmap(bitmap);
}

}  // namespace

Playback::Playback(std::string source, bool streaming)
    : source_(std::move(source)), streaming_(streaming) {}

bool Playback::restart() {
    crtmedia_extractor* source = nullptr;
    const auto opened = streaming_ ? crtmedia_extractor_create_from_url(source_.c_str(), &source)
                                   : crtmedia_extractor_create(source_.c_str(), &source);
    if (opened != CRTMEDIA_OK) return false;
    extractor_.reset(source);
    codec_.reset();
    for (uint32_t index = 0; index < crtmedia_extractor_track_count(source); ++index) {
        crtmedia_format* track = nullptr;
        if (crtmedia_extractor_track_format(source, index, &track) != CRTMEDIA_OK) return false;
        const std::unique_ptr<crtmedia_format, decltype(&crtmedia_format_release)>
            format(track, crtmedia_format_release);
        const char* mime = nullptr;
        if (crtmedia_format_get_string(track, CRTMEDIA_FORMAT_KEY_MIME, &mime) != CRTMEDIA_OK ||
            std::strncmp(mime, "video/", 6) != 0) continue;
        crtmedia_codec* decoder = nullptr;
        if (crtmedia_codec_create_decoder(track, &decoder) != CRTMEDIA_OK) continue;
        codec_.reset(decoder);
        if (crtmedia_extractor_select_track(source, index) != CRTMEDIA_OK) return false;
        break;
    }
    if (!codec_) return false;

    input_ended_ = false;
    finished_ = false;
    pending_.reset();
    if (read_image(image_, start_pts_) != Read::frame) return false;
    frames_ = 1;
    crtmedia_player* clock = nullptr;
    if (crtmedia_player_create(&clock) != CRTMEDIA_OK) return false;
    clock_.reset(clock);
    return crtmedia_player_play(clock_.get()) == CRTMEDIA_OK;
}

Playback::Read Playback::read_image(sk_sp<SkImage>& image, int64_t& pts) {
    for (;;) {
        crtmedia_frame frame{};
        int drained = 0;
        const auto result = crtmedia_codec_dequeue_output(codec_.get(), &frame, nullptr, &drained);
        if (result == CRTMEDIA_OK) {
            if (drained) return Read::end;
            pts = frame.timestamp_us;
            image = convert(frame);
            crtmedia_frame_release(&frame);
            return image && pts != CRTMEDIA_FRAME_TIMESTAMP_NONE ? Read::frame : Read::error;
        }
        if (result != CRTMEDIA_WOULD_BLOCK || input_ended_) return Read::error;

        crtmedia_sample sample{};
        int eof = 0;
        if (crtmedia_extractor_read_sample(extractor_.get(), &sample, &eof) != CRTMEDIA_OK) return Read::error;
        const auto queued = crtmedia_codec_queue_input(codec_.get(), sample.data, sample.size, sample.pts_us,
            eof ? CRTMEDIA_CODEC_BUFFER_FLAG_END_OF_STREAM : CRTMEDIA_CODEC_BUFFER_FLAG_NONE);
        if (!eof) crtmedia_sample_release(&sample);
        if (queued != CRTMEDIA_OK) return Read::error;
        input_ended_ = eof != 0;
    }
}

bool Playback::paused() const {
    return crtmedia_player_get_state(clock_.get()) == CRTMEDIA_PLAYER_STATE_PAUSED;
}

bool Playback::toggle_pause() {
    if (finished_) return restart();
    return (paused() ? crtmedia_player_play(clock_.get()) : crtmedia_player_pause(clock_.get())) == CRTMEDIA_OK;
}

bool Playback::advance(bool& changed) {
    changed = false;
    if (finished_ || paused()) return true;
    if (!pending_) {
        const auto next = read_image(pending_, pending_pts_);
        if (next == Read::error) return false;
        if (next == Read::end) {
            finished_ = changed = true;
            return true;
        }
    }

    if (pending_pts_ - start_pts_ <= crtmedia_player_get_clock_us(clock_.get())) {
        image_ = std::move(pending_);
        ++frames_;
        changed = true;
    }
    return true;
}
