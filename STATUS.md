# Project status

## Current coverage

| Area | Status |
| --- | --- |
| Repository layout and documentation | Complete (EX-00) |
| Hello C and C++ | Build, test, and run passed on Linux/x86_64 in an amd64 container and on native macOS/ARM64 ([EX-01](docs/acceptance/ex-01-hello.md)) |
| Filesystem, threading, and network | Build, test, and run passed on Linux/x86_64 and native macOS/ARM64. The three relocated packages passed in the Linux Examples suite. [Acceptance results](docs/acceptance/dev-core-examples.md) |
| Graphics and UI | Full SDK builds and headless tests passed on Linux/x86_64 and macOS/ARM64. Native GPU presentation, resize, and UI pointer and keyboard input passed on macOS/ARM64 ([EX-02](docs/acceptance/ex-02-graphics-ui.md)) |
| Media and Web | Full SDK builds and headless tests passed on Linux/x86_64 and macOS/ARM64. Native local video playback, WebView rendering, and worker shutdown passed on macOS/ARM64 ([EX-03](docs/acceptance/ex-03-media-web.md)) |
| Showcase | Full SDK build and headless test passed on Linux/x86_64 and macOS/ARM64. Native composition, local and HTTP video playback, worker teardown, and signed VSIX Build and Run passed on macOS/ARM64 ([EX-04](docs/acceptance/ex-04-showcase.md)) |
| Example and Showcase CI, package relocation | All nine examples passed packaging and offline replay in [hosted Examples CI](docs/acceptance/dev-core-examples.md#hosted-examples-ci). The [hosted Showcase CI](docs/acceptance/ex-05-distribution.md#github-actions) also passed. |
| Quick Starts and contribution guide | [Linux, macOS, and Windows guides](docs/getting-started.md), [contribution guide](CONTRIBUTING.md), [Showcase screenshots](showcase/crt-showcase/README.md), and [verified host coverage](docs/compatibility.md#verified-coverage) are available (EX-06) |

The CI target is Linux/x86_64 with CRT-CLI 0.7.0, Dev SDK 0.6.0 for the basic examples, and Full SDK 0.6.0 serial 2 for the upper-stack examples and Showcase. The published VSIX 0.5.0 is the editor baseline. See [compatibility](docs/compatibility.md) for the release tags and results by host and test mode.

The [acceptance records](docs/acceptance/README.md) cover all nine examples and the CRT Showcase.
