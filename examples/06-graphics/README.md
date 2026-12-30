# 06 · Graphics

Draws a Skia scene directly into a native GPU window using public `crtgfx` APIs. Each frame acquires the next presentation image, wraps it as a Skia surface, and submits it for display. Resize the window to see the same scene redrawn at the new size with its aspect ratio preserved.

Install CRT-CLI 0.7.0 and Full SDK 0.6.0 serial 2 for your host. [Setup guide](../../docs/getting-started.md) · [EX-02 release pins](../../docs/acceptance/ex-02-graphics-ui.md#release-pins)

Run from this directory with the pinned SDK content SHA-256 and absolute host tool paths. The window requires a desktop session and the host GPU backend. On Linux the GPU window requires Wayland and Vulkan.

```text
crt-cli build --project . --sdk <sdk-content-sha256> --cc <clang> --cxx <clang++> --linker <linker> --ar <archiver>
crt-cli test --project .
crt-cli run --project .
```

The headless `scene-test` renders the same scene into a raster Skia surface and checks four reference pixels. In the window, look for the blue and mint circles and the three colored bars. Resize the window, then close it to exit the application.
