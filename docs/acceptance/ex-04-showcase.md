# EX-04 · CRT Showcase acceptance

## Release inputs

The independent [Showcase app](../../showcase/crt-showcase/README.md) built with the signed Full SDK 0.6.0 serial 2 and CRT-CLI 0.7.0. The replay reused the exact [Full SDK and CLI pins](ex-02-graphics-ui.md#release-pins) and verified both installed SDKs.

## Results

Replay date: 2026-12-31.

| Environment | Build and headless test | Native desktop |
| --- | --- | --- |
| macOS 27.2.1 ARM64, Apple Clang 21.0.0, Xcode `ld` and `ar`, macOS SDK 27.2 | Passed | Metal presentation, native controls, MediaView, and WebView passed together in one window |
| Ubuntu 26.04.1 x86_64 in an amd64 container on ARM64, Clang/LLD/LLVM 21.1.8 | Passed with networking disabled and release inputs mounted read-only | Untested in this container |

The headless `showcase-test` checked reference pixels for the dashboard and all three composited surfaces. It paused playback with a pointer event, verified that the presented frame stayed unchanged, then sent Enter and verified that playback advanced. The test also verified that the bundled WebView page finished loading and that WebView shutdown completed. Linux replays used a copy of the Showcase directory and the released SDK, with the producer and other example trees absent.

### macOS desktop replay

1. Run `crt-cli run --project showcase/crt-showcase`. The native window showed the Skia graph, video in the MediaView, and the bundled **Field notes** WebView page at the same time.
2. Click **Pause**, press **Enter** while the control is focused, then click **Restart**. The pause and resume events both reported frame 30, and restart returned to frame 1. The video reached EOF after 96 frames while the WebView page remained visible.
3. Run again with `-- --stream http://127.0.0.1:<port>/signal.mp4` against a loopback file server with byte-range support. The server returned HTTP `206` and the MediaView again reached EOF after 96 frames.
4. Close the window after each run. The application exited `0` both times. The SDK's `crtweb_host`, `WebProcess`, and `NetworkProcess` were observed while the window was open. Their PIDs were gone after the applications exited. The WebView shutdown took 558 ms for the bundled clip and 538 ms for the HTTP stream.

The macOS linker reported the SDK's deprecated `-force_symbols_[not_]weak_list` option and duplicate `-lobjc` arguments. The builds and tests completed successfully.

The replay captured the window after pausing the bundled clip at frame 30 and during HTTP playback. Both captures show the graph, transport controls, MediaView, and WebView in the native window. [Paused bundled playback](../images/showcase/macos-bundled-paused.png) · [HTTP playback](../images/showcase/macos-http-playing.png)

### Published VS Code extension

The signed `webos21.crt-vscode` 0.5.0 VSIX (SHA-256 `5eeaeab448fd305e1d4279a392726635dd4bafaac14055c6737017e91c971fea`) was installed into an isolated VS Code 1.151.1 ARM64 profile. The replay opened a fresh copy of the project with the pinned SDK and tool paths declared in its local `.sdk.json`. Workspace trust prompts were disabled in the test profile. The extension's Build approval dialog was accepted, and **CRT: Build** and **CRT: Run** each exited `0`. The Run task opened the native Showcase, and the observed Web worker PIDs were gone after the window closed. [Published VSIX](https://github.com/webos21/crt-vscode/releases/tag/v0.5.0)

The extension exported eight compilation database entries. An Apple clangd 21.0.0 language-server check using that database reported zero diagnostics for `showcase.cpp` and resolved `crtweb::WebView` to the header in the pinned Full SDK.
