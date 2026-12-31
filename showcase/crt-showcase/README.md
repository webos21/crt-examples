# CRT Showcase

An independent Full SDK app that composites Skia graphics, `crtui` controls, a `MediaView`, and a WebView into one native window. The video starts automatically. **Pause**, **Resume**, and **Restart** control playback. Click a control or use **Tab** and **Enter**. The WebView loads the bundled **Field notes** page in a separate worker.

## Build and run

Install the signed Full SDK 0.6.0 serial 2 and CRT-CLI 0.7.0 for your host. Run from this project directory with the SDK content SHA-256 and the absolute host tool paths. [Setup guide](../../docs/getting-started.md) · [Exact release pins](../../docs/acceptance/ex-02-graphics-ui.md#release-pins)

```text
crt-cli build --project . --sdk <sdk-content-sha256> --cc <clang> --cxx <clang++> --linker <linker> --ar <archiver>
crt-cli test --project .
crt-cli run --project .
```

The headless test checks the three composited surfaces, exercises the CRT UI adapter to pause and resume the media, and shuts down the SDK Web worker. The desktop run uses the host GPU and a native desktop session. Linux desktop launch requires Wayland and Vulkan.

The default eight-second video is bundled with the app. To use HTTP, serve `assets/signal.mp4` from a server with byte-range support and pass its URL. CRT selects the first supported video track and presents its pictures using the media clock.

```text
crt-cli run --project . -- --stream http://127.0.0.1:8000/signal.mp4
```

## Composition

`crtui` owns the widget tree and routes native input to the playback controls. The Skia compositor receives a graphics scene, decoded video frames for the MediaView, and frames from the WebView. Native presentation uses a GPU-backed Skia surface. The video is decoded into CPU pixels and uploaded for composition. Closing the window calls WebView shutdown before the app exits.

[`assets/signal.mp4`](assets/signal.mp4) is an original silent 320×180 H.264 animation, generated at 12 fps from colored rectangles and a grid. It and the [bundled HTML](assets/index.html) are covered by the repository's [Apache-2.0 license](../../LICENSE). The MP4 SHA-256 is `35a5413923d294959a76afc58c7740f2311c5c5f60f365f9bd72b03bbb151b62`.

[EX-04 acceptance results](../../docs/acceptance/ex-04-showcase.md)
