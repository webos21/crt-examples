# EX-03 · Media and Web acceptance

## Release inputs

Both projects built from independent copies with [the pinned Full SDK 0.6.0 serial-2 and CRT-CLI 0.7.0 releases](ex-02-graphics-ui.md#release-pins). The replay used the exact signed archives for each host. `crt-cli sdk verify` passed for both installed SDKs.

## Results

Replay date: 2026-12-31.

| Environment | Build and headless tests | Native desktop |
| --- | --- | --- |
| macOS 27.2.1 ARM64, Apple Clang 21.0.0, Xcode `ld` and `ar`, macOS SDK 27.2 | `clip-test` and `page-test` passed | Local video playback, local WebView rendering, and worker shutdown passed |
| Ubuntu 26.04.1 x86_64 in an amd64 container on ARM64, Clang/LLD/LLVM 21.1.8 | `clip-test` and `page-test` passed with container networking disabled | Untested in this container |

`clip-test` decoded all 48 frames of the bundled H.264 fixture, checked increasing presentation timestamps and the expected pixel change as the square moved, and reached EOF. `page-test` launched the SDK Web runtime, loaded the bundled HTML, matched the document title and a reference background pixel, and completed shutdown in 536 ms on macOS and 618 ms in the Linux container.

The Linux replay mounted the examples and release inputs read-only. The macOS replay ran `crt-cli build`, `test`, and `run` from outside the example directories using `--project` to verify that bundled assets resolve in the normal CLI workflow.

### macOS desktop replay

1. Run [Media](../../examples/07-media/README.md) with its bundled fixture. The native window showed the square moving across the grid. The app reported `presented=48 dropped=0` at EOF and `crt-cli run` exited `0` after closing the window.
2. Run [Web](../../examples/09-web/README.md) and confirm that the native window shows **Local CRT WebView** and **Offline page**. While the window was open, the process tree contained `crtweb_host`, `WebProcess`, and `NetworkProcess` from the pinned SDK's `libexec/crtweb` directory. After clicking the window's close control, the app completed WebView shutdown in 545 ms, `crt-cli run` exited `0`, and all three observed worker PIDs were gone.

The macOS link emitted the existing SDK policy warning that `-force_symbols_[not_]weak_list` is deprecated. Linking the media app also warned about duplicate `-lobjc` arguments. Both applications and tests linked successfully.
