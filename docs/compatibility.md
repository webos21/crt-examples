# Compatibility and version pins

## Initial release baseline

| Input | Baseline | Linux/x86_64 release |
| --- | --- | --- |
| CRT-CLI | 0.7.0 | [`v0.7.0+linux.x64`](https://github.com/webos21/crt-cli/releases/tag/v0.7.0%2Blinux.x64) |
| Development SDK (`dev`, `02-cxx`) | 0.6.0 | [`v0.6.0+linux.x64`](https://github.com/webos21/crt/releases/tag/v0.6.0%2Blinux.x64) |
| Full SDK (`full`, `06-web`) | 0.6.0 serial 2 | [`v0.6.0+full.linux.x64.2`](https://github.com/webos21/crt/releases/tag/v0.6.0%2Bfull.linux.x64.2) |
| CRT for VS Code | 0.5.0 | [`v0.5.0`](https://github.com/webos21/crt-vscode/releases/tag/v0.5.0) |

CRT-CLI 0.7.0 consumes the installable serial-2 Full SDK artifacts. Use the exact host tag from the release table on other platforms. Host Tools are a separate public input for a workflow that explicitly uses a shell or source port. [CRT-CLI release matrix](https://github.com/webos21/crt-cli#download-crt-cli-070) · [Host Tools release record](https://github.com/webos21/crt/blob/main/docs/acceptance/host_tools_acceptance.md#host-tools-060-publication-2026-12-11)

## Project pins

- Release `crt-examples` and the Showcase on independent version schedules. Each example owns its `crt.json` manifest and CLI-format `crt.lock`.
- Declare the SDK profile and version in `crt.json`. Record the reviewed host, release tag, release-manifest digest, SDK content and toolchain contract identities, and CLI release identity with the project inputs. Record the VSIX version and digest when exercising editor workflows.
- Preserve the CLI-generated format for `crt.lock`. A CLI-generated unresolved lock is portable. Resolve the exact host-specific inputs in the working copy from the reviewed project pin. Keep machine-local paths in the CLI's ignored local configuration and retain the resolved lock with the corresponding acceptance evidence. [CRT-CLI SDK selection and lock contract](https://github.com/webos21/crt-cli/blob/main/docs/reference/bootstrap_contract.md#sdk-store-and-exact-inputs)
- Update pins per project with an explicit change and a replay on the affected host and profile. Keep the stable pins in CI and give release-candidate jobs their own inputs and results.

## Verified coverage

The table records this repository's results for the release baseline above.
Headless passes are not desktop or editor qualification. **Unverified** means
there is no recorded repository run for that host and mode.

| Host | Dev build, test, run | Full build and headless run | Native desktop | Relocated packages | Showcase VSIX |
| --- | --- | --- | --- | --- | --- |
| [Linux/x86_64](quick-start/linux.md) | Passed · [Hello C and C++](acceptance/ex-01-hello.md), [Filesystem, Threading, Network](acceptance/dev-core-examples.md) | Passed · Graphics, Media, UI, Web, Showcase | Passed on Vulkan/Wayland · [screen content, input, resize, and close](acceptance/linux-x64.md#interactive-run) | Passed on GitHub Actions · [all nine examples](acceptance/dev-core-examples.md#hosted-examples-ci) and [Showcase](acceptance/ex-05-distribution.md#github-actions) | Unverified |
| [macOS/ARM64](quick-start/macos.md) | Passed · [Hello C and C++](acceptance/ex-01-hello.md), [Filesystem, Threading, Network](acceptance/dev-core-examples.md) | Passed · Graphics, Media, UI, Web, Showcase | Passed · [Graphics and UI](acceptance/ex-02-graphics-ui.md), [Media and Web](acceptance/ex-03-media-web.md), [Showcase](acceptance/ex-04-showcase.md) | Unverified | Passed · [Build, Run, compilation database, and clangd](acceptance/ex-04-showcase.md#published-vs-code-extension) |
| [Linux/ARM64](quick-start/linux.md) | Passed · all five Dev examples | Passed · Graphics, Media, UI, Web, Showcase | Unverified | Unverified | Unverified |
| [Windows/x64](quick-start/windows.md) | Passed · all five Dev examples | Passed · Graphics, Media, UI, Web, Showcase | Results differ by machine. [Intel UHD 630](acceptance/windows-x64.md#second-host-replay-2027-01-02): Graphics, Media, and UI passed, and WebView text was missing in Web and Showcase. [Earlier host](acceptance/windows-x64.md#results): Media and UI passed, Graphics and Showcase failed during GPU setup, and Web failed before page verification. | Unverified | Unverified |
| [Windows/ARM64](quick-start/windows.md) | Passed · all five Dev examples | Passed · Graphics, Media, UI, Web, Showcase | Unverified | Unverified | Unverified |

Native macOS acceptance covered Metal presentation, resize, pointer and keyboard input, local video and Web content, and Web worker shutdown. The Showcase also verified local and loopback HTTP playback. Linux CI verified headless behavior and the bundled Web worker shutdown in the relocated Web and Showcase archives. [Native Showcase evidence](acceptance/ex-04-showcase.md#macos-desktop-replay) · [Distribution evidence](acceptance/ex-05-distribution.md#results)

The hosted matrix covers headless builds, tests and launches of all nine
examples and the Showcase on five hosts. On Windows x64 a headless pass
does not clear the recorded desktop failures: the Web test checks the title
and background, not text glyphs. A CRT DLL replacement in a copy of the
SDK verified the font fix on the second host, but is not a new public pin.
[Five-host CI evidence](acceptance/native-ci.md) · [Windows acceptance evidence](acceptance/windows-x64.md)

Upstream tracks its own CLI and SDK replays and editor coverage for the published hosts. [CRT-CLI 0.7.0 release replay](https://github.com/webos21/crt-cli/blob/main/docs/compatibility.md#cli-070-public-release-with-dev-and-full-sdk-060-p2-04-2026-12-30) · [CRT for VS Code release coverage](https://github.com/webos21/crt-vscode#install-050)
