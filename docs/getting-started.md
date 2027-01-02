# Getting started

Use CRT-CLI 0.7.0 with Dev SDK 0.6.0 for [Hello C](../examples/01-hello-c/README.md), [Hello C++](../examples/02-hello-cpp/README.md), [Filesystem](../examples/03-filesystem/README.md), [Threading](../examples/04-threading/README.md), and [Network](../examples/05-network/README.md). Use Full SDK 0.6.0 serial 2 for the graphics, media, UI, and Web examples and the [CRT Showcase](../showcase/crt-showcase/README.md).

| Quick Start | Repository evidence |
| --- | --- |
| [Linux](quick-start/linux.md) | Hosted headless verification on x64 and arm64; physical desktop and offline package relocation on x64 only, in separate runs. |
| [macOS](quick-start/macos.md) | ARM64 headless builds and native Full SDK windows, including the Showcase. |
| [Windows](quick-start/windows.md) | Hosted headless verification on x64 and arm64. Physical x64 shows mixed desktop results. [Acceptance evidence](acceptance/windows-x64.md) |

Clone the examples and run the Quick Start commands from the repository root.

```sh
git clone https://github.com/webos21/crt-examples.git
cd crt-examples
```

## Verify and install the releases

1. Download the CLI archive, its checksum file, and both detached signatures. For each SDK profile, download the SDK archive, release manifest, named toolchain contract, and their signatures. Keep CLI and SDK files in separate directories so their checksum files can keep their original names. [Host release links](https://github.com/webos21/crt-cli#download-crt-cli-070)
2. Verify signatures and SHA-256 digests before extracting the CLI or installing the SDK. Verify the publisher public key against the independently published fingerprint. Use the reviewed release identities in the host guides. [Publisher verification commands and fingerprint](https://github.com/webos21/crt/blob/main/docs/security/publisher_signing.md)
3. Extract the verified CLI archive, put its executable on `PATH`, and confirm `crt-cli --version` reports `0.7.0`. Install the SDK with the command below on Linux or macOS. The Windows guide includes the same install in PowerShell.

Set `sdk_archive`, `sdk_manifest`, `manifest_sha256`, and `publisher_key` to the verified archive path, manifest path, manifest digest, and trusted PEM path. Repeat the install for each profile you plan to use.

```sh
crt-cli --version
crt-cli sdk install --archive "$sdk_archive" --release-manifest "$sdk_manifest" \
  --release-manifest-sha256 "$manifest_sha256" --publisher-key "$publisher_key" \
  --signature "$sdk_archive.sig"
crt-cli sdk list
```

Set `sdk_id` to the installed directory name shown by `sdk list` and verify the installed contents.

```sh
crt-cli sdk verify "$sdk_id"
```

Use the **SDK content SHA-256** with `build --sdk`. The first build records the selected SDK and tool identities in the project lock. Subsequent `test` and `run` commands use that binding. Use `crt-cli configure` to change the binding of a project already set up. [Pin policy](compatibility.md#project-pins)

## Open a project in VS Code

Install the signature-verified CRT for VS Code 0.5.0 with **Extensions: Install from VSIX...**. Open a trusted folder containing `crt.json`, set `crt.cliPath` to the absolute path of the CLI, and use **CRT: Project Info** to inspect the selection before **CRT: Build** or **CRT: Run**. The macOS Showcase replay also checked compilation database export and clangd. [Extension downloads](https://github.com/webos21/crt-vscode#install-050) · [Showcase editor replay](acceptance/ex-04-showcase.md#published-vs-code-extension)
