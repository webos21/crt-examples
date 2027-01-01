# History

## Unreleased

- Established the repository layout for independent SDK examples, the CRT Showcase, and external acceptance.
- Documented the public release baseline, project pin policy, and acceptance criteria for clean builds, runtime behavior, and relocated packages.
- Added independent Hello C and Hello C++ projects and verified both with the signed Dev SDK 0.6.0 and CRT-CLI 0.7.0 on Linux/x86_64 and macOS/ARM64. [EX-01 acceptance](docs/acceptance/ex-01-hello.md)
- Added independent Skia graphics and `crtui` counter projects for the signed Full SDK 0.6.0 serial 2. Verified Linux/x86_64 and macOS/ARM64 headless tests and native Metal presentation, resize, and UI input on macOS/ARM64. [EX-02 acceptance](docs/acceptance/ex-02-graphics-ui.md)
- Added independent local video playback and offline WebView examples. Verified decode and Web worker tests on Linux/x86_64 and macOS/ARM64, and native rendering and worker teardown on macOS/ARM64. [EX-03 acceptance](docs/acceptance/ex-03-media-web.md)
- Added the standalone CRT Showcase with Skia graphics, `crtui` controls, MediaView playback from a bundled clip or HTTP, and a bundled WebView page. Verified native presentation and the signed VSIX workflow on macOS/ARM64 and the headless integration test in a Linux/x86_64 container. [EX-04 acceptance](docs/acceptance/ex-04-showcase.md)
- Added separate Examples and Showcase CI workflows and a local verification driver. Verified the public SDK installation, independent builds and tests, and offline replay of all seven relocated Linux/x86_64 app packages. [EX-05 acceptance](docs/acceptance/ex-05-distribution.md)
- Added Linux, macOS, and Windows Quick Starts, a contributor guide, native Showcase screenshots, and a compatibility table backed by repository acceptance results. Recorded the passing hosted Examples CI and Showcase CI runs and their package artifacts. [Quick Starts](docs/getting-started.md) · [Hosted CI evidence](docs/acceptance/ex-05-distribution.md#github-actions)
- Added independent Dev SDK filesystem, threading, and loopback HTTP examples. Verified Linux/x86_64 and macOS/ARM64 builds, tests, and launches, and offline replay of all nine example packages. [Acceptance results](docs/acceptance/dev-core-examples.md)
