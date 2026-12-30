# Work queue

## Completed

- [x] **EX-00 · Repository foundation.** Establish the directory layout, repository roles, SDK and CLI pin policy, and external acceptance criteria.
- [x] **EX-01 · Hello C and C++ consumers.** Implement `01-hello-c` and `02-hello-cpp` as independent Dev SDK projects. Build, test, and run both with the pinned public releases. Verify the expected output, zero exit status, and SDK libc++ linkage for C++. [Acceptance results](docs/acceptance/ex-01-hello.md)
- [x] **EX-02 · Full SDK graphics and UI.** Implement `06-graphics` and `08-ui`. Verify headless rendering and input handling on Linux/x86_64 and macOS/ARM64, plus native window rendering, resize, pointer and keyboard activation, and clean shutdown on macOS/ARM64. [Acceptance results](docs/acceptance/ex-02-graphics-ui.md)
- [x] **EX-03 · Media and Web consumers.** Implement `07-media` and `09-web`. Verify headless decoding, page rendering, and worker shutdown on macOS/ARM64 and Linux/x86_64. Confirm native playback, page rendering, and worker shutdown on macOS/ARM64. [Acceptance results](docs/acceptance/ex-03-media-web.md)

## Planned

- [ ] **EX-04 · CRT Showcase.** Integrate graphics, `crtui`, streaming media and `MediaView`, and a WebView in one reference app. Verify a complete interaction flow and opening, building, and running the project from the released VSIX.
- [ ] **EX-05 · External distribution acceptance.** Start with Linux/x86_64. Verify public release inputs, automate independent build and runtime checks, and replay a relocated package in a runtime-only environment. Add `scripts/verify-examples.py`, `examples-ci.yml`, and `showcase-ci.yml` as the corresponding checks become available.
- [ ] **EX-06 · Documentation and community.** Publish host-specific quick starts, contribution guidance, screenshots or recordings, and evidence-backed compatibility notes.

The next work item is EX-04. Filesystem, threading, and networking have reserved paths and can follow as separate contributions.
