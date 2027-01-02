# History

Completed work is recorded by date. The [monthly archive](docs/history/README.md) preserves earlier entries. Current work belongs in [TODO](TODO.md).

## 2027-01-02

### Replay Windows x64 on a second host

With LLVM 22.1.8, all nine examples and the Showcase passed the native build, test, and smoke replay. Graphics, Media, and UI passed on the desktop. WebView text was missing in Web and the Showcase, traced to the relative font directory in the Full SDK font configuration. [Windows acceptance](docs/acceptance/windows-x64.md#second-host-replay-2027-01-02)

### Replay Linux x86_64 on a physical host

All nine examples and the Showcase passed the native build, test, and smoke replay. The five GUI projects ran on Wayland with Vulkan. Screen content and resize were confirmed by the user, and input, close, and Web worker shutdown were logged. [Linux acceptance](docs/acceptance/linux-x64.md)

## 2027-01-01

### Align documentation ownership and native CI

Added the documentation index and monthly history archive. Examples and Showcase now share a five-host verification matrix and a final CI gate. The gate accepts a verified documentation-only skip, while code changes and manual runs require the full matrix. [Documentation index](docs/README.md) · [CI acceptance](docs/acceptance/native-ci.md)

### Verify the Windows x64 examples

Fixed the loopback fixture's Winsock send flags and the Graphics and Web link dependencies. The local replay built all nine examples and the Showcase. The Windows record includes the headless and desktop results, the D3D12 adapter comparison, and the Web host termination trace. The same change passed both Linux x86_64 package workflows. [Windows acceptance](docs/acceptance/windows-x64.md)

### Extend the Dev examples and package replay

Added independent Filesystem, Threading, and Network examples. Linux x86_64 and macOS ARM64 passed the builds, tests, and launches. The hosted Linux package replay passed for all nine examples and the Showcase. [Dev core evidence](docs/acceptance/dev-core-examples.md) · [Hosted replay](docs/acceptance/ex-05-distribution.md)

### Document the platform Quick Starts and Showcase

Added platform installation recipes, the contributor guide, native Showcase screenshots, and a compatibility table linked to measured results. [Quick Starts](docs/getting-started.md) · [Compatibility](docs/compatibility.md)
