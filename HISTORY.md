# History

## Unreleased

- Established the repository layout for independent SDK examples, the CRT Showcase, and external acceptance.
- Documented the public release baseline, project pin policy, and acceptance criteria for clean builds, runtime behavior, and relocated packages.
- Added independent Hello C and Hello C++ projects and verified both with the signed Dev SDK 0.6.0 and CRT-CLI 0.7.0 on Linux/x86_64 and macOS/ARM64. [EX-01 acceptance](docs/acceptance/ex-01-hello.md)
- Added independent Skia graphics and `crtui` counter projects for the signed Full SDK 0.6.0 serial 2. Verified Linux/x86_64 and macOS/ARM64 headless tests and native Metal presentation, resize, and UI input on macOS/ARM64. [EX-02 acceptance](docs/acceptance/ex-02-graphics-ui.md)
- Added independent local video playback and offline WebView examples. Verified decode and Web worker tests on Linux/x86_64 and macOS/ARM64, and native rendering and worker teardown on macOS/ARM64. [EX-03 acceptance](docs/acceptance/ex-03-media-web.md)
