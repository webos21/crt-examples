# 07 · Media

Plays a local H.264 video in a native window. The public `crtmedia` demuxer decodes the MP4 with FFmpeg, the player clock schedules frames by presentation timestamp, and Skia draws the decoded RGBA pixels into the window's framebuffer. The last decoded picture stays visible until the window closes.

Install CRT-CLI 0.7.0 and Full SDK 0.6.0 serial 2. [Setup guide](../../docs/getting-started.md) · [Exact release pins](../../docs/acceptance/ex-02-graphics-ui.md#release-pins)

From this directory, substitute the SDK content SHA-256 and absolute tool paths.

```text
crt-cli build --project . --sdk <sdk-content-sha256> --cc <clang> --cxx <clang++> --linker <linker> --ar <archiver>
crt-cli test --project .
crt-cli run --project .
```

Watch the square move across the grid. The bundled clip runs for four seconds, then the app reports playback completion. Close the window to exit. Pass `-- /path/to/video.mp4` after the `run` command to play a different local H.264 file with picture only. The headless `clip-test` checks all 48 frames, their timestamps, a reference pixel that changes during playback, and EOF.

## Fixture

[`assets/signal.mp4`](assets/signal.mp4) is an original silent animation created for this example and covered by the repository's [Apache-2.0 license](../../LICENSE). It is a 320×180 H.264 stream at 12 frames per second. The checked-in SHA-256 is `b90971915e83b4140675a1a28fd77552565332158d0a8e3ba1ede47657619df8`.

To regenerate the animation from geometric primitives, run FFmpeg with `libx264` enabled. The example and its test use the decoder in the released SDK.

```sh
ffmpeg -f lavfi -i 'color=c=0x101a2b:s=320x180:r=12:d=4' \
  -f lavfi -i 'color=c=0x60dbbd:s=48x48:r=12:d=4' \
  -filter_complex '[0:v]drawgrid=w=40:h=30:t=1:c=0x263b55[grid];[grid][1:v]overlay=x=24+56*t:y=72:shortest=1' \
  -frames:v 48 -an -c:v libx264 -threads 1 -crf 20 -pix_fmt yuv420p -movflags +faststart assets/signal.mp4
```
