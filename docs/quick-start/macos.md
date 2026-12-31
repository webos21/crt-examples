# macOS Quick Start

The public CLI targets Apple Silicon and declares macOS 15.0 or later. The repository's native acceptance ran on macOS 27.2.1 ARM64 with Apple Clang 21.0.0, Xcode `ld` and `ar`, and macOS SDK 27.2. [Upstream release requirements](https://github.com/webos21/crt-cli#download-crt-cli-070) · [Repository coverage](../compatibility.md#verified-coverage)

## Install the tools and SDK

Install Xcode and its development tools. In the terminal you will build from, check that `xcrun --sdk macosx --show-sdk-path` finds the macOS SDK and `xcrun --find clang` finds the toolchain. If you have multiple Xcode installations, select the developer directory for this shell, for example `export DEVELOPER_DIR=/Applications/Xcode.app/Contents/Developer`.

Get [CRT-CLI 0.7.0](https://github.com/webos21/crt-cli/releases/tag/v0.7.0%2Bmacos.arm64), the [Dev SDK 0.6.0](https://github.com/webos21/crt/releases/tag/v0.6.0%2Bmacos.arm64), and [Full SDK 0.6.0 serial 2](https://github.com/webos21/crt/releases/tag/v0.6.0%2Bfull.macos.arm64.2). Follow the [release verification and installation steps](../getting-started.md#verify-and-install-the-releases) using the [macOS Dev pins](../acceptance/ex-01-hello.md#macosarm64) and [macOS Full pins](../acceptance/ex-02-graphics-ui.md#macosarm64).

## Build and run

Set `dev_sdk` to the installed Dev content SHA-256 and run from the repository root. `run` should print `Hello from CRT C!`.

```sh
macos_sdk=$(xcrun --sdk macosx --show-sdk-path)
crt-cli build --project examples/01-hello-c --sdk "$dev_sdk" --os-sdk "$macos_sdk" \
  --cc "$(xcrun --find clang)" --cxx "$(xcrun --find clang++)" \
  --linker "$(xcrun --find ld)" --ar "$(xcrun --find ar)"
crt-cli test --project examples/01-hello-c
crt-cli run --project examples/01-hello-c
```

Set `full_sdk` to the installed Full content SHA-256. In a desktop session, the Showcase should open one window with a graph, playback controls, the bundled video, and **Field notes**. Click **Pause**, press **Enter** to resume from the focused button, then close the window. Add `-- --smoke` to the `run` command for a headless check.

```sh
crt-cli build --project showcase/crt-showcase --sdk "$full_sdk" --os-sdk "$macos_sdk" \
  --cc "$(xcrun --find clang)" --cxx "$(xcrun --find clang++)" \
  --linker "$(xcrun --find ld)" --ar "$(xcrun --find ar)"
crt-cli test --project showcase/crt-showcase
crt-cli run --project showcase/crt-showcase
```

[Showcase screenshots and usage](../../showcase/crt-showcase/README.md) · [Verified desktop and VSIX steps](../acceptance/ex-04-showcase.md)
