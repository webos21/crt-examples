#ifndef CRT_EXAMPLES_SHOWCASE_PLAYBACK_H
#define CRT_EXAMPLES_SHOWCASE_PLAYBACK_H

#include <crtmedia/codec.h>
#include <crtmedia/extractor.h>
#include <crtmedia/player.h>
#include "include/core/SkImage.h"

#include <memory>
#include <string>

class Playback {
public:
    Playback(std::string source, bool streaming);
    bool restart();
    bool toggle_pause();
    bool advance(bool& changed);
    bool paused() const;
    bool finished() const { return finished_; }
    int frames() const { return frames_; }
    SkImage* image() const { return image_.get(); }

private:
    enum class Read { frame, end, error };
    Read read_image(sk_sp<SkImage>& image, int64_t& pts);

    std::string source_;
    bool streaming_;
    std::unique_ptr<crtmedia_extractor, decltype(&crtmedia_extractor_release)>
        extractor_{nullptr, crtmedia_extractor_release};
    std::unique_ptr<crtmedia_codec, decltype(&crtmedia_codec_release)> codec_{nullptr, crtmedia_codec_release};
    std::unique_ptr<crtmedia_player, decltype(&crtmedia_player_release)> clock_{nullptr, crtmedia_player_release};
    sk_sp<SkImage> image_;
    sk_sp<SkImage> pending_;
    int64_t start_pts_ = 0;
    int64_t pending_pts_ = 0;
    bool input_ended_ = false;
    bool finished_ = false;
    int frames_ = 0;
};

#endif
