# EX-01 · Hello C and C++ acceptance

## Results

Replay date: 2026-12-31. Each project started from its own copy of the EX-01 sources and a fresh unresolved `crt.lock`. The first build resolved the reviewed SDK content and contract. Test and run reused that lock without modifying it.

| Environment | `01-hello-c` | `02-hello-cpp` |
| --- | --- | --- |
| Ubuntu 26.04.1 LTS x86_64 in a Docker Desktop amd64 container on ARM64, Ubuntu Clang/LLD/LLVM 21.1.8, glibc 2.43 | Build, test, run passed | Build, test, run passed |
| Native macOS 27.2.1 ARM64, Apple Clang 21.0.0, Xcode `ld` and `ar`, macOS SDK 27.2 | Build, test, run passed | Build, test, run passed with a linker warning |

The Linux container had networking disabled and received only read-only copies of the examples, verified release assets, publisher key, and replay driver. Its compiler tools came from the Ubuntu packages. The macOS run used a separate SDK store and selected the installed SDK with `--sdk-root`, `--sdk-contract`, and `--contract-sha256`.

For both hosts and each project, `crt-cli build`, `crt-cli test`, and `crt-cli run` exited `0`. The CLI test receipt recorded `greeting-test` exiting `0` without a timeout, and the C++ link used the SDK's `libc++.a`. The run and a direct executable check confirmed `Hello from CRT C!` and `Hello from CRT C++!`, with one newline and exit status `0`. Xcode `ld` warned that `-force_symbols_[not_]weak_list` is deprecated when linking the macOS C++ executable and its test.

Reproduce the CLI checks using the [setup guide](../getting-started.md) and the [C](../../examples/01-hello-c/README.md) or [C++](../../examples/02-hello-cpp/README.md) project commands. To inspect the `greeting-test` outcome and link commands, open `out/native/last-build.json` immediately after `crt-cli test`.

## Release pins

Both projects request `dev` / `02-cxx` at `v0.6.0` and use CRT-CLI 0.7.0. Use the SDK manifest SHA-256 for `sdk install` and the SDK content SHA-256 for `build --sdk` with the default installed store.

### Linux/x86_64

[Dev SDK `v0.6.0+linux.x64`](https://github.com/webos21/crt/releases/tag/v0.6.0%2Blinux.x64) · [CRT-CLI `v0.7.0+linux.x64`](https://github.com/webos21/crt-cli/releases/tag/v0.7.0%2Blinux.x64)

| Input | SHA-256 |
| --- | --- |
| `crt-cli-0.7.0-linux-x86_64.tar.xz` | `1eca8a5859b4f0839a27618d8ede07bb40db41fbeaa3e9bebeb0d27afeae736f` |
| `crt-v0.6.0-linux-x86_64-dev.tar.xz` | `7f9fe53e67b3c390a00b8fd08df932b9de2b4d279f3bc724622c1e686a714fea` |
| `release-manifest-dev-linux-x86_64.json` | `f3f314fbbccacb8cc0d43d163c776bbe07ed7bb8e56bd98bad747d852c97cab0` |
| `crt-v0.6.0-linux-x86_64-dev-toolchain.json` | `1c9c92233979ebebf0a6d8ef4bc9b604c7f07a1da00e7dc21150782c1cfeae3a` |
| SDK content identity | `7c6ee50d6d2ea9005830d4a45a1311ed6230ee2e46b93f893479e40088ab3ad3` |

### macOS/ARM64

[Dev SDK `v0.6.0+macos.arm64`](https://github.com/webos21/crt/releases/tag/v0.6.0%2Bmacos.arm64) · [CRT-CLI `v0.7.0+macos.arm64`](https://github.com/webos21/crt-cli/releases/tag/v0.7.0%2Bmacos.arm64)

| Input | SHA-256 |
| --- | --- |
| `crt-cli-0.7.0-macos-aarch64.tar.xz` | `1e0b5a68aa02c51ea191c1b372a0c45f90918597b62eb01443ed3eadd253f687` |
| `crt-v0.6.0-macos-aarch64-dev.tar.xz` | `d3b0035573662978ba679a3f9245377201245b7982144b50a698997ee63c8dc4` |
| `release-manifest-dev-macos-aarch64.json` | `ceee657d83e2fe8ea1ce1dea0b0aa5c80d3ce69d7a45c04f92b8e6be0720268a` |
| `crt-v0.6.0-macos-aarch64-dev-toolchain.json` | `4996fc762dd58ab8877dd8d74394f49d8dba02188567f5c77ccf82b7eccb361e` |
| SDK content identity | `0a60afc9e65b0ab7e1d953ebfb247b7e4eccf435ea23b6f1b5eeaea89dd7ff32` |

The public downloads were checked against the pinned publisher key and detached signatures for the CLI archive, SDK archive, SDK release manifest, toolchain contract, and both checksum lists. The archive and contract digests matched their checksum records and the CLI verified the installed SDK content. [Publisher signing policy](https://github.com/webos21/crt/blob/main/docs/security/publisher_signing.md) · [Upstream release record](https://github.com/webos21/crt-cli/blob/main/docs/compatibility.md#cli-070-public-release-with-dev-and-full-sdk-060-p2-04-2026-12-30)
