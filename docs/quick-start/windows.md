# Windows Quick Start

Use native x64 or ARM64 inputs to try Hello C. This recipe follows the upstream CLI and SDK workflow. Builds, native windows, and package relocation for this repository are unverified on Windows. [Repository coverage](../compatibility.md#verified-coverage) · [Upstream release qualification](https://github.com/webos21/crt-cli/blob/main/docs/compatibility.md#cli-070-public-release-with-dev-and-full-sdk-060-p2-04-2026-12-30)

| Architecture | CRT-CLI 0.7.0 | Dev SDK 0.6.0 | Full SDK 0.6.0 serial 2 |
| --- | --- | --- | --- |
| x64 | [CLI](https://github.com/webos21/crt-cli/releases/tag/v0.7.0%2Bwindows.x64) | [Dev](https://github.com/webos21/crt/releases/tag/v0.6.0%2Bwindows.x64.2) | [Full](https://github.com/webos21/crt/releases/tag/v0.6.0%2Bfull.windows.x64.2) |
| ARM64 | [CLI](https://github.com/webos21/crt-cli/releases/tag/v0.7.0%2Bwindows.arm64) | [Dev](https://github.com/webos21/crt/releases/tag/v0.6.0%2Bwindows.arm64.2) | [Full](https://github.com/webos21/crt/releases/tag/v0.6.0%2Bfull.windows.arm64.2) |

## Install the tools and SDK

Install native LLVM and the Windows SDK import libraries for your architecture. Upstream's replay uses LLVM 22.1.8 and the `um/x64` or `um/arm64` directory of the Windows SDK. [Upstream tool discovery](https://github.com/webos21/crt-cli/blob/main/tools/ci_bootstrap.py)

Follow the [release verification steps](../getting-started.md#verify-and-install-the-releases), extract the verified CLI, and put it on `PATH`. Get the manifest and SDK content digests for your architecture from the [SDK release qualification record](https://github.com/webos21/crt/blob/main/docs/acceptance/release_qualification.md). In PowerShell set `$sdkArchive`, `$sdkManifest`, `$manifestSha`, and `$publisherKey` to the corresponding verified Dev release inputs.

```powershell
crt-cli --version
crt-cli sdk install --archive $sdkArchive --release-manifest $sdkManifest `
  --release-manifest-sha256 $manifestSha --publisher-key $publisherKey `
  --signature "${sdkArchive}.sig"
crt-cli sdk list
```

Set `$sdkId` to the installed directory name shown by `sdk list` and verify the installed contents.

```powershell
crt-cli sdk verify $sdkId
```

## Build and run Hello C

From the repository root, set `$devSdk` to the Dev SDK content SHA-256. Update the tool and Windows SDK paths to match your installation. The directory passed to `--os-sdk` should contain `kernel32.lib`. Select `arm64` in place of `x64` for native ARM64 tools and libraries.

```powershell
$llvmBin = 'C:\Program Files\LLVM\bin'
$sdkLib = 'C:\Program Files (x86)\Windows Kits\10\Lib\<version>\um\x64'
crt-cli build --project examples/01-hello-c --sdk $devSdk --os-sdk $sdkLib `
  --cc "$llvmBin\clang.exe" --cxx "$llvmBin\clang++.exe" `
  --linker "$llvmBin\ld.lld.exe" --ar "$llvmBin\llvm-ar.exe"
crt-cli test --project examples/01-hello-c
crt-cli run --project examples/01-hello-c
```

The expected output is `Hello from CRT C!`. To try a Full SDK sample, install the matching serial-2 SDK, supply its content identity with the same toolchain flags, and use `crt-cli test` before trying a desktop run. [Full SDK Showcase project](../../showcase/crt-showcase/README.md) · [How to report a host result](../../CONTRIBUTING.md#report-an-issue-or-host-result)
