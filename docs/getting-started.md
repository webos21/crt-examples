# Getting started

Start with [Hello C](../examples/01-hello-c/README.md) or [Hello C++](../examples/02-hello-cpp/README.md) for the Dev SDK. Use [Graphics](../examples/06-graphics/README.md), [Media](../examples/07-media/README.md), [UI](../examples/08-ui/README.md), or [Web](../examples/09-web/README.md) to open a native window with the Full SDK. Each project builds independently using the public SDK and CRT-CLI releases.

The [CRT Showcase](../showcase/crt-showcase/README.md) brings graphics, native controls, MediaView, and WebView together in a single Full SDK application.

## Prepare the public tools

1. Choose the signed CRT-CLI 0.7.0 and the Dev SDK 0.6.0 assets for your host. Graphics, media, UI, Web, and the Showcase use Full SDK 0.6.0 serial 2. [Versioned host downloads](https://github.com/webos21/crt-cli#download-crt-cli-070)
2. Verify the release assets using the trusted publisher key and the published signatures and digests. Keep the SDK archive, its release manifest, and the corresponding toolchain contract together. The CLI installation command needs the full release-manifest SHA-256. [Publisher verification guide](https://github.com/webos21/crt/blob/main/docs/security/publisher_signing.md) · [SDK release records](https://github.com/webos21/crt/blob/main/docs/acceptance/release_qualification.md)
3. Install the required external Clang/LLVM tools and host OS SDK. Put the verified CLI on `PATH` or invoke it by absolute path. Use absolute paths to Clang, Clang++, the linker, and the archiver. The Linux replay used `ld.lld` and `llvm-ar`. The macOS replay used Xcode's `ld` and `ar`, with an explicit `--os-sdk` pointing to the macOS SDK. On Windows, provide the OS SDK import-library path through `CRT_WINDOWS_SDK_LIBPATH` or `--os-sdk`. [CRT-CLI local workflow](https://github.com/webos21/crt-cli#try-the-local-workflow)

## Install the SDK and choose an example

Replace the angle-bracket placeholders with your verified inputs. Use the [Dev SDK pins](acceptance/ex-01-hello.md#release-pins) or [Full SDK serial-2 pins](acceptance/ex-02-graphics-ui.md#release-pins) for the exact manifest digest and SDK content identity on Linux/x86_64 and macOS/ARM64.

```text
crt-cli --version
crt-cli sdk install --archive <archive> --release-manifest <manifest> --release-manifest-sha256 <manifest-sha256> --publisher-key <trusted-public-key> --signature <archive.sig>
crt-cli sdk list
```

Confirm the CLI reports `0.7.0` and the installed SDK matches the pinned identity. Open either example directory and follow its build, test, and run commands. The first successful build resolves that working copy's `crt.lock` for the selected SDK and toolchain. The checked-in lock starts unresolved so the same project can be opened on either host.

## Open a project in VS Code

Install the signed CRT for VS Code 0.5.0 release with **Extensions: Install from VSIX...**. Open a trusted folder containing `crt.json`, set `crt.cliPath` to the absolute path of the verified CLI, and use **CRT: Project Info** to inspect SDK selection before running **CRT: Build** or **CRT: Run**. [Extension installation and verified hosts](https://github.com/webos21/crt-vscode#install-050)
