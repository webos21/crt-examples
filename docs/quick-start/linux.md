# Linux Quick Start

The repository verified x86_64 headless builds and package relocation using Ubuntu 26.04.1 LTS with Clang, LLD, and LLVM 21.1.8. Upstream also publishes ARM64 (`aarch64`) releases for Ubuntu 26.04 with glibc 2.43. The examples in this repository are unverified on Linux/ARM64. [Repository coverage](../compatibility.md#verified-coverage) · [Upstream host requirements](https://github.com/webos21/crt-cli#download-crt-cli-070)

| Architecture | CRT-CLI 0.7.0 | Dev SDK 0.6.0 | Full SDK 0.6.0 serial 2 |
| --- | --- | --- | --- |
| x86_64 | [CLI](https://github.com/webos21/crt-cli/releases/tag/v0.7.0%2Blinux.x64) | [Dev](https://github.com/webos21/crt/releases/tag/v0.6.0%2Blinux.x64) | [Full](https://github.com/webos21/crt/releases/tag/v0.6.0%2Bfull.linux.x64.2) |
| ARM64 | [CLI](https://github.com/webos21/crt-cli/releases/tag/v0.7.0%2Blinux.arm64) | [Dev](https://github.com/webos21/crt/releases/tag/v0.6.0%2Blinux.arm64) | [Full](https://github.com/webos21/crt/releases/tag/v0.6.0%2Bfull.linux.arm64.2) |

## Build on Ubuntu 26.04

Install the host toolchain. Full SDK examples also require the system graphics and media libraries shown in the second command.

```sh
sudo apt-get update
sudo apt-get install clang lld llvm libc6-dev
sudo apt-get install libvulkan1 libwayland-client0 libxkbcommon0 libva2 libva-drm2 libdrm2
```

Follow the [release verification and installation steps](../getting-started.md#verify-and-install-the-releases). On x86_64 use the [Dev pins](../acceptance/ex-01-hello.md#linuxx86_64) and [Full pins](../acceptance/ex-02-graphics-ui.md#linuxx86_64). For ARM64 use the matching signed [upstream release records](https://github.com/webos21/crt/blob/main/docs/acceptance/release_qualification.md).

Set `dev_sdk` to the installed Dev content SHA-256. Run these commands from the repository root. Success prints `Hello from CRT C!`. To try C++, use `examples/02-hello-cpp` with the same Dev SDK.

```sh
crt-cli build --project examples/01-hello-c --sdk "$dev_sdk" \
  --cc /usr/bin/clang --cxx /usr/bin/clang++ --linker /usr/bin/ld.lld --ar /usr/bin/llvm-ar
crt-cli test --project examples/01-hello-c
crt-cli run --project examples/01-hello-c
```

Set `full_sdk` to the installed Full content SHA-256 to build the Showcase. The smoke run loads the bundled video and local Web page and checks UI input without opening a window.

```sh
crt-cli build --project showcase/crt-showcase --sdk "$full_sdk" \
  --cc /usr/bin/clang --cxx /usr/bin/clang++ --linker /usr/bin/ld.lld --ar /usr/bin/llvm-ar
crt-cli test --project showcase/crt-showcase
crt-cli run --project showcase/crt-showcase -- --smoke
```

To try a desktop launch, run `crt-cli run --project showcase/crt-showcase` from a Wayland session with a working Vulkan driver. One x86_64 host [passed desktop launch, screen content, input, resize, and close](../acceptance/linux-x64.md#interactive-run).

## Reproduce CI with Docker

With Python 3 and Docker, use a fresh output directory. This command runs the Linux x86_64 build and offline package replay and downloads the pinned public inputs itself. [Verification driver](../../scripts/README.md) · [Hosted run evidence](../acceptance/ex-05-distribution.md#github-actions)

```sh
python3 scripts/verify-examples.py verify --suite all --output /tmp/crt-example-packages
```
