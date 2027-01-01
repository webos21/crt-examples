# Work queue

## Completed

- [x] **EX-00 · Repository foundation.** Establish the directory layout, repository roles, SDK and CLI pin policy, and external acceptance criteria.
- [x] **EX-01 · Hello C and C++ consumers.** Implement `01-hello-c` and `02-hello-cpp` as independent Dev SDK projects. Build, test, and run both with the pinned public releases. Verify the expected output, zero exit status, and SDK libc++ linkage for C++. [Acceptance results](docs/acceptance/ex-01-hello.md)
- [x] **EX-02 · Full SDK graphics and UI.** Implement `06-graphics` and `08-ui`. Verify headless rendering and input handling on Linux/x86_64 and macOS/ARM64, plus native window rendering, resize, pointer and keyboard activation, and clean shutdown on macOS/ARM64. [Acceptance results](docs/acceptance/ex-02-graphics-ui.md)
- [x] **EX-03 · Media and Web consumers.** Implement `07-media` and `09-web`. Verify headless decoding, page rendering, and worker shutdown on macOS/ARM64 and Linux/x86_64. Confirm native playback, page rendering, and worker shutdown on macOS/ARM64. [Acceptance results](docs/acceptance/ex-03-media-web.md)
- [x] **EX-04 · CRT Showcase.** Integrate graphics, `crtui`, local and HTTP media in a MediaView, and a WebView. Verify the native interaction flow and the released VSIX build, run, and compilation database on macOS/ARM64. [Acceptance results](docs/acceptance/ex-04-showcase.md)
- [x] **EX-05 · External distribution acceptance.** Add the verification driver and the independent Examples and Showcase CI workflows. Verify Linux/x86_64 public SDK installs, builds, tests, packaging, and offline replay of the relocated apps in a runtime-only environment. [Acceptance results](docs/acceptance/ex-05-distribution.md)
- [x] **EX-06 · Documentation and community.** Add [OS Quick Starts](docs/getting-started.md), the [contribution guide](CONTRIBUTING.md), [native Showcase screenshots](showcase/crt-showcase/README.md), and [verified compatibility](docs/compatibility.md#verified-coverage) with hosted CI evidence.
- [x] **Filesystem, threading, and network.** Add independent Dev SDK projects for a binary file round-trip, a mutex-protected worker sum, and libcurl HTTP on loopback. Verify builds and launches on Linux/x86_64 and macOS/ARM64 and include the packages in Examples CI. [Acceptance results](docs/acceptance/dev-core-examples.md)
