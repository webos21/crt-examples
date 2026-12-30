# EX-02 · Graphics and UI acceptance

## Results

Replay date: 2026-12-31. Both projects were built from independent copies with fresh project locks, the signed Full SDK 0.6.0 serial 2, and CRT-CLI 0.7.0.

| Environment | Build and headless tests | Native desktop |
| --- | --- | --- |
| macOS 27.2.1 ARM64, Apple Clang 21.0.0, Xcode `ld` and `ar`, macOS SDK 27.2 | `scene-test` and `counter-test` passed | Graphics presentation and resize, UI pointer and keyboard activation, and both window closes passed |
| Ubuntu 26.04.1 x86_64 in an amd64 container on ARM64, Ubuntu Clang/LLD/LLVM 21.1.8 | `scene-test` and `counter-test` passed | Untested in this container |

The Linux container mounted the examples and release inputs read-only and ran with networking disabled and the producer source trees absent. `scene-test` verified four pixels in a raster Skia render. `counter-test` passed pointer press/release and Enter events through the public adapter, checked one activation for each, and verified that the count label's pixels changed.

### macOS desktop replay

1. Run the [graphics project](../../examples/06-graphics/README.md). In the `CRT Graphics` window, check the circles and bars. Drag a window corner to resize it, then close it. The window showed the expected scene before and after resizing. `crt-cli run` reported Metal frames at `1280x720` and `1430x820` device pixels, logged the close event, and exited `0`.
2. Run the [UI project](../../examples/08-ui/README.md). Click **Add one**, press **Enter** on the focused button, and close the window. The UI showed `Count: 0`, `Count: 1`, and then `Count: 2`. The screenshots and frame log agreed, and `crt-cli run` exited `0` after the close event.

On macOS both projects built and tested successfully while Xcode `ld` emitted the SDK link-policy warning that `-force_symbols_[not_]weak_list` is deprecated.

## Release pins

Both projects request `full` / `06-web` at `v0.6.0`. Install the serial-2 release using its exact manifest SHA-256, then bind the project using `build --sdk` with the SDK content SHA-256 below. [Full SDK release record](https://github.com/webos21/crt/blob/main/docs/acceptance/release_qualification.md#full-sdk-060-serial-2-public-releases)

### Linux/x86_64

[Full SDK `v0.6.0+full.linux.x64.2`](https://github.com/webos21/crt/releases/tag/v0.6.0%2Bfull.linux.x64.2) · [CRT-CLI `v0.7.0+linux.x64`](https://github.com/webos21/crt-cli/releases/tag/v0.7.0%2Blinux.x64)

| Input | SHA-256 |
| --- | --- |
| `crt-cli-0.7.0-linux-x86_64.tar.xz` | `1eca8a5859b4f0839a27618d8ede07bb40db41fbeaa3e9bebeb0d27afeae736f` |
| `crt-v0.6.0-linux-x86_64-06-web.tar.xz` | `9584ffd318b17b26730ff63bdd42f967b087ec2890280bbfeaa884e0811ac042` |
| `release-manifest-linux-x86_64.json` | `985f85cc7d5cfb4e383661dd644a15f33176c2dbf9cb597d4d0cfd829dca3b63` |
| `crt-v0.6.0-linux-x86_64-06-web-toolchain.json` | `1e166f635d4ddfead7f3893121323fcff941425fd09595dd19bcf94f9fadbbb4` |
| SDK content identity | `5e6b230d7347e1dfe8a8bf82cc085338baa1ac4e13be67fa4acf929cfcb4a304` |

### macOS/ARM64

[Full SDK `v0.6.0+full.macos.arm64.2`](https://github.com/webos21/crt/releases/tag/v0.6.0%2Bfull.macos.arm64.2) · [CRT-CLI `v0.7.0+macos.arm64`](https://github.com/webos21/crt-cli/releases/tag/v0.7.0%2Bmacos.arm64)

| Input | SHA-256 |
| --- | --- |
| `crt-cli-0.7.0-macos-aarch64.tar.xz` | `1e0b5a68aa02c51ea191c1b372a0c45f90918597b62eb01443ed3eadd253f687` |
| `crt-v0.6.0-macos-aarch64-06-web.tar.xz` | `bbfaab2c95f48e887f2a24d464ab94e07e1d8d4b0ffee65994ca4f38c1d3c876` |
| `release-manifest-macos-aarch64.json` | `dc3369b8ae966898a3c24274ff0f334821f2afc1bbba4232f79125f4a9334b79` |
| `crt-v0.6.0-macos-aarch64-06-web-toolchain.json` | `319823582ab4c076862b4b71dc8409a569b80679ea782610db783ce6cc5dd18b` |
| SDK content identity | `11157cc67de510f7e353d196d9cd6ca0a77938f60819ef5ce74c37f0d411f12b` |

The replay verified the detached signatures of the SDK archive, release manifest, toolchain contract, CLI archive, and the two checksum lists for each host. The archive and contract matched their published digests, and `crt-cli sdk verify` passed for each installed SDK. [Publisher signing policy](https://github.com/webos21/crt/blob/main/docs/security/publisher_signing.md)
