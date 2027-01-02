# CRT Examples

`crt-examples` is an independent consumer of the public CRT SDK. The examples, Showcase, and acceptance tests exercise the SDK as an external developer receives it. Every example uses public headers, libraries, and released tools from a checkout of this repository alone.

Build the first five examples with the public Dev SDK 0.6.0, and the Graphics,
Media, UI, Web and [CRT Showcase](showcase/crt-showcase/README.md) projects with
Full SDK 0.6.0 serial 2. Both use CRT-CLI 0.7.0. Start with the
[Quick Starts](docs/getting-started.md) or the [documentation index](docs/README.md).

## Repositories

| Repository | Responsibility and issue ownership |
| --- | --- |
| [CRT](https://github.com/webos21/crt) | Produces the runtime and SDK. Owns libc, PAL, graphics, media, UI, and Web runtime defects. Its internal examples support runtime development and regression testing. |
| [CRT-CLI](https://github.com/webos21/crt-cli) | Owns SDK installation and selection, application build and link behavior, and CLI run and packaging interfaces. |
| [CRT for VS Code](https://github.com/webos21/crt-vscode) | Owns editor integration, including clangd, tasks, and launching projects from VS Code. |
| `crt-examples` | Owns public API sample code, tutorials, the Showcase, and external SDK acceptance. |

## Example projects

| Project | SDK profile | Consumer scenario |
| --- | --- | --- |
| [01-hello-c](examples/01-hello-c/README.md) | Dev | C entry point, libc, and CLI execution |
| [02-hello-cpp](examples/02-hello-cpp/README.md) | Dev | C++ standard library, ABI, and CLI execution |
| [03-filesystem](examples/03-filesystem/README.md) | Dev | Binary file round-trip, directory listing, and cleanup |
| [04-threading](examples/04-threading/README.md) | Dev | Mutex-protected sum and worker joins |
| [05-network](examples/05-network/README.md) | Dev | SDK libcurl HTTP response and timeout on loopback |
| [06-graphics](examples/06-graphics/README.md) | Full | Native window, Skia, and GPU rendering |
| [07-media](examples/07-media/README.md) | Full | FFmpeg-backed playback |
| [08-ui](examples/08-ui/README.md) | Full | `crtui` widgets and input handling |
| [09-web](examples/09-web/README.md) | Full | CRT WebView and its worker runtime |
| [crt-showcase](showcase/crt-showcase/README.md) | Full | Integrated graphics, media, UI, and Web reference app |

Each project builds from its own directory. Its `crt.json` declares the SDK
profile and version, and its checked-in `crt.lock` is unresolved so the first
build can bind it to the installed host SDK. Exact verification inputs are
recorded in the [acceptance pins](scripts/acceptance-pins.json).

The nine examples and Showcase passed headless checks on five native hosts.
Linux/x86_64 is the verified package-relocation host. Desktop and editor
coverage are narrower; some Windows desktop runs exposed GPU or Web issues
that the headless checks do not cover. See [STATUS](STATUS.md) for the
verified scope and [TODO](TODO.md) for the follow-ups.

## Documentation

- [Quick Starts](docs/getting-started.md) cover installing the public tools and launching the examples on [Linux](docs/quick-start/linux.md), [macOS](docs/quick-start/macos.md), and [Windows](docs/quick-start/windows.md).
- [Compatibility](docs/compatibility.md) records the baseline releases and verified build, desktop, distribution, and editor coverage.
- [Contributing](CONTRIBUTING.md) covers changes to examples and docs, host verification reports, and issue routing.
- [Acceptance](docs/acceptance/README.md) defines how to verify independent build, launch, and package relocation.
- [Linux distribution replay](tests/distribution/README.md) describes how to build an application archive and verify it in a runtime-only container.
- [Tests](tests/README.md), [scripts](scripts/README.md), and [workflows](.github/workflows/README.md) describe the local and CI acceptance checks.

Project code and documentation are licensed under [Apache-2.0](LICENSE), unless otherwise noted. SDK components and third-party assets retain their own license and notice requirements.
