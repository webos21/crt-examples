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

## Host coverage goals

| Host | Planned coverage | Repository evidence |
| --- | --- | --- |
| Linux/x86_64 | Initial CI host for all implemented examples and the Showcase | [Public SDK installation and offline package replay](acceptance/ex-05-distribution.md) passed for six examples and Showcase in amd64 containers |
| macOS/ARM64 | Native GUI and Full SDK consumers | [Hello C and C++](acceptance/ex-01-hello.md), headless and desktop [Graphics and UI](acceptance/ex-02-graphics-ui.md), [Media and Web](acceptance/ex-03-media-web.md), and [Showcase](acceptance/ex-04-showcase.md) |
| Windows/x64 | Native GUI and Web worker launch | Pending |
| Linux/ARM64 | C/C++, headless tests, and GUI where supported | Pending |
| Windows/ARM64 | C/C++ and supported Full SDK components | Pending |

The upstream CLI release replay covers Dev and Full SDK applications in hosted sessions. Upstream desktop and editor checks have their own host coverage. This repository records a pass for a specific host, project, and test mode once it has an [acceptance result](acceptance/README.md). [CRT-CLI 0.7.0 release replay](https://github.com/webos21/crt-cli/blob/main/docs/compatibility.md#cli-070-public-release-with-dev-and-full-sdk-060-p2-04-2026-12-30) · [CRT for VS Code release coverage](https://github.com/webos21/crt-vscode#install-050)
