# Windows x64 acceptance

The 2027-01-01 replay used Windows 11 25H2 (build 26200.10251), LLVM 23.1.5, and the x64 import libraries from Windows SDK 10.0.28000.0. It started at `bf7a3d9` and replayed the Network, Graphics, and Web changes in this repository update in fresh project copies. The CLI and SDKs came from the signed public Windows x64 releases.

| Input | Release | SHA-256 |
| --- | --- | --- |
| CRT-CLI | [`v0.7.0+windows.x64`](https://github.com/webos21/crt-cli/releases/tag/v0.7.0%2Bwindows.x64) | Archive `04672dceba2840a089787b0f9040017cb12a84e0a201e84665b4dd99191fa404` |
| Dev SDK | [`v0.6.0+windows.x64.2`](https://github.com/webos21/crt/releases/tag/v0.6.0%2Bwindows.x64.2) | Manifest `4b5d33b217795f0a4f9aa8e806680d3247242dabb4b2b82b1677e0b4549c8988` · content `0f6e1a9c8fc4ebd256aaa2db30fe3840b4acb32e404bc265dbb2a80215035bf0` · toolchain `ea6d978c6f9496d17fcda746a1729caf372879399c5befa3b88fb794ae6565ac` |
| Full SDK | [`v0.6.0+full.windows.x64.2`](https://github.com/webos21/crt/releases/tag/v0.6.0%2Bfull.windows.x64.2) | Manifest `de3d473a89b68836ce03807286976cb98cbbdff3b50ca91594265fab9abf9df3` · content `fac090110384b405c493f84b53d68e55220eaa5565c9c862df6d9c6444f052eb` · toolchain `bce04b2f57ff81b5719c50478626323c2b08dc33b4aaa62b772f4e96d048a3e2` |

Use the Dev SDK for projects 01–05 and the Full SDK for projects 06–09 and the Showcase. The replay verified the installed Dev SDK in an isolated store and built against its root and pinned toolchain contract. It selected the Full SDK by content identity from an isolated, verified store. [Windows installation and toolchain setup](../quick-start/windows.md)

```powershell
crt-cli build --project $project --sdk $sdkContentSha --os-sdk $sdkLib `
  --cc "$llvmBin\clang.exe" --cxx "$llvmBin\clang++.exe" `
  --linker "$llvmBin\ld.lld.exe" --ar "$llvmBin\llvm-ar.exe"
crt-cli test --project $project
crt-cli run --project $project
# Use this launch for the Full SDK headless check.
crt-cli run --project $project -- --smoke
```

## Results

| Project | Build | Test and run | Native desktop |
| --- | --- | --- | --- |
| 01 Hello C | Passed | Passed. `Hello from CRT C!` | Console |
| 02 Hello C++ | Passed | Passed. `Hello from CRT C++!` | Console |
| 03 Filesystem | Passed | Passed. Binary round-trip, directory listing, and cleanup | Console |
| 04 Threading | Passed | Passed. Four workers joined with sum 10,000 | Console |
| 05 Network | Passed | Passed. Loopback HTTP 200, exact body, and timeout | Console |
| 06 Graphics | Passed | Passed. Raster scene and reference pixels | Failed creating the D3D12 device at index 0 |
| 07 Media | Passed | Passed. Decoded 48 frames to EOF | Passed. Displayed 48 frames, dropped zero, and closed cleanly |
| 08 UI | Passed | Passed. Pointer and keyboard activation and repaint | Passed. Click and Enter advanced the count from 0 to 2, and the window closed cleanly |
| 09 Web | Passed | Failed. Web host terminated before page verification | Failed before the bundled page was rendered |
| CRT Showcase | Passed | Failed. Web worker or page failed during headless composition | Failed creating the native GPU window |

The Network fixture omits `MSG_DONTWAIT` on Windows, where Winsock has no equivalent per-call send flag. The loopback client is waiting for a small fixed response. The Graphics and Web app and test manifests now link `crtmedia` explicitly because the Windows static `crtgfx_skia` bridge references `crtmedia_gpu_frame_release`.

## Hosted Linux CI

Both Linux/x86_64 workflows passed at commit `2ab5d13`. The hosted runs built and tested all nine examples and the Showcase, then launched their relocated packages. [Examples CI](https://github.com/webos21/crt-examples/actions/runs/53152597528) · [Showcase CI](https://github.com/webos21/crt-examples/actions/runs/53152597577)

## GPU device selection

Graphics reaches `crtgfx_gpu_device_create(0)` and returns `CRTGFX_ERROR_UNSUPPORTED` (`-2`). The Showcase's GPU window setup also fails. The signed SDK's D3D12 backend orders hardware adapters first and requests feature level 12_0 on the selected index. Its WARP fallback during enumeration runs when the adapter list is empty. [SDK producer implementation](https://github.com/webos21/crt/blob/9259232b0783b936bc982ab31d8fc36ec3a1a00f/libcrtgfx/src/arch/windows/gpu_win32.c)

A direct Windows check enumerated adapters with `IDXGIFactory1::EnumAdapters1` and called `D3D12CreateDevice` at feature levels 11_0, 11_1, and 12_0 on each adapter. Both Intel HD Graphics 4000 (index 0) and NVIDIA GeForce GTX 670M (index 1) returned `DXGI_ERROR_UNSUPPORTED` (`0x887a0004`) at all three levels. Microsoft Basic Render Driver (index 2) and explicit WARP via `IDXGIFactory4::EnumWarpAdapter` returned `S_OK` at all three levels.

A diagnostic copy of Graphics explicitly selected index 2. It presented a 640×360 frame, presented again at 784×441 after resize, and exited cleanly. The result isolates the native Graphics failure to the selection of adapter 0 on this host.

## Web host termination

In a diagnostic copy, the app completed the host handshake and polled for three seconds without submitting HTML. The host stayed alive with no termination callback. Submitting either the bundled page or a minimal offline page with only the expected title and background color reproduced the termination. This narrows the failure to Web host activity after HTML submission.

Both Web launches report `Web worker stopped before shutdown`. CDB followed the headless CLI run and its child processes. The child with a PE image size of `0x36000` matched the SDK's `crtweb_host.exe`. It loaded the SDK's private `libcrtweb.dll` and `libc.dll`, then exited with `0x4B110006`, the Windows CRT encoding of `SIGABRT`. The application then exited with status 1. The trace also recorded first-chance access violations in those SDK modules. The release DLL exposes export symbols, which did not resolve the source location that triggered the abort. [CRT signal exit encoding](https://github.com/webos21/crt/blob/9259232b0783b936bc982ab31d8fc36ec3a1a00f/libc/include/private/crt_signal_backend.h)

Windows package relocation and Showcase VSIX coverage were outside this replay.

## Native CI driver follow-up

On the same Windows x64 machine, the native driver replay at `6fdc13d` built, tested, and ran all nine examples and the Showcase with the same signed releases. The isolated run used a short temporary path, set `TMPDIR`, and created a fresh SDK store under an isolated Windows user profile. The Web smoke check verified the bundled page and shut down its worker in 695 ms. The Showcase completed headless composition and shut down its Web worker in 670 ms.

The follow-up exercised headless launches. The earlier native GPU limitation and Web abort remain recorded for their original run conditions. [Native replay procedure](../../scripts/README.md#native-verification) · [Hosted results](native-ci.md)

## Second host replay (2027-01-02)

A second physical Windows x64 machine replayed all nine examples and the Showcase at `4d003a6` with the same CLI, Dev SDK, and Full SDK releases listed above. The headless driver passed every build, test, and smoke launch. The desktop session showed one new failure: WebView text is missing in Web and the Showcase.

| Host input | Value |
| --- | --- |
| OS | Windows 11 Pro 24H2 (build 26100.9711), x64 |
| CPU and GPU | Intel Core i7-8700, Intel UHD Graphics 630 (driver 31.0.101.2140) |
| Session | Remote Desktop |
| LLVM | 22.1.8 (`x86_64-pc-windows-msvc`) |
| Windows SDK import libraries | 10.0.28000.0, `um/x64` |
| Driver tools | Python 3.11.9, OpenSSL 3.6.1 |

The [driver instructions](../../scripts/README.md#native-verification) ask for Python 3.12 or newer. This run used 3.11.9 with the repository driver unchanged. A local wrapper only stopped the driver from deleting its work directory, so the desktop launches could reuse the builds.

```powershell
python scripts/verify-examples.py native --host win-x64 `
  --llvm-bin 'C:\Program Files\LLVM\bin' --output C:\crtv\out
# Desktop launches, with the driver's isolated USERPROFILE and short TEMP
crt-cli run --project $project
```

### Desktop results

| Project | Observed |
| --- | --- |
| 06 Graphics | Passed. The scene was presented at 640x360 on GPU backend 1, presented again at 1920x1009 after maximize, and the window closed cleanly. |
| 07 Media | Passed. Video was visible, 48 frames were presented with zero dropped, and the window closed cleanly. |
| 08 UI | Passed. A click advanced the count from 2 to 3 and Enter advanced it to 4. The log shows the count had moved from 0 to 2 before the automated input. |
| 09 Web | Failed on text. The page background, panel, and badge were drawn with no text, before and after maximize. The worker shut down in 701 ms. |
| CRT Showcase | Failed on WebView text. Native text, graphics, video replay and pause, and maximize worked. The WebView panel had no text. The worker stopped in 674 ms. |

The Web smoke check passed on this host. It verifies the page title and one background pixel, so it does not detect missing text.

### WebView text diagnosis

The Web application was also launched directly, with the Web runtime variables set to the installed SDK as CRT-CLI sets them. The SDK and the CLI were not modified.

| Launch | Text |
| --- | --- |
| SDK `share/crt/web-fonts.conf` | Missing |
| Same, with `HOME` set to the isolated profile | Missing |
| A copy of the file with the relative font `<dir>` replaced by the absolute `/c/...` path | Rendered |

The shipped file names its fonts with `<dir prefix="relative">../fonts/crtweb</dir>`, and the font files were present. Replacing that entry restores the text. The producer traced the cause to the Windows CRT `realpath()`, which returned a `C:\\...` path for the `/c/...` configuration path, so fontconfig treated the font directory as relative. The successful launch also reported `Fontconfig error: No writable cache directories`, listing a producer build path and `/.cache/fontconfig`.

The D3D12 device creation failure and the Web host abort from the first replay did not occur on this machine. HTTP stream playback, package relocation, and the VSIX were not exercised.

A `libc.dll` with the producer fix, swapped into a copy of the Full SDK, drew all Web text with the shipped configuration. The fix is not in a published SDK, so the released inputs above still show no text.
