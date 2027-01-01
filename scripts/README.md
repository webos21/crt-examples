# Verification scripts

## Native verification

Use Python 3.12 or newer, curl, OpenSSL, and the host toolchain from the [Quick Starts](../docs/getting-started.md). The driver authenticates the signed public releases in [acceptance-pins.json](acceptance-pins.json), creates an isolated SDK store and fresh project copies, and checks the build, test, and smoke launch of each selected project. It writes the resolved SDK locks and outcomes to `native-results.json`.

```sh
python scripts/verify-examples.py native --host linux-arm64 --llvm-bin /usr/lib/llvm-21/bin --output /tmp/crt-native
```

Host names are `linux-x64`, `linux-arm64`, `macos-arm64`, `win-x64`, and `win-arm64`. macOS uses Xcode tools via `xcrun`. On Windows, pass the native LLVM `bin` directory, put OpenSSL on `PATH`, and use an empty output directory with a short writable parent for Web worker socket paths. Use `--suite examples` or `--suite showcase` for a single suite. The default is both.

## Linux x86_64 package replay

Run `verify-examples.py` with Python 3 and Docker. The driver uses two Linux/x86_64 containers and writes the app archives, SHA-256 files, build results, and relocation log to an empty output directory. The build results include each project's resolved SDK lock, test outcomes, and launch output.

```sh
python3 scripts/verify-examples.py verify --output /tmp/crt-acceptance
```

Use `--suite examples` for all nine examples or `--suite showcase` for the integrated app. The default suite runs both. The internal `build` and `replay` phases run inside the builder and runtime containers respectively.

The builder downloads the exact releases in [acceptance-pins.json](acceptance-pins.json), checks the CLI archive and checksum list and each SDK archive, release manifest, and toolchain contract against their detached signatures, and verifies the installed SDKs. It builds every project in a fresh copy, moves the installed SDK store, and repeats the builds with the existing project locks before testing and packaging. [Publisher key and signature format](https://github.com/webos21/crt/blob/main/docs/security/publisher_signing.md)

To replay with pre-downloaded inputs, pass `--release-cache /path/to/cache`. Place the CLI archive, signed checksum list, and their signatures under `cli/`. Place each SDK's archive, release manifest, toolchain contract, and their signatures under `dev/` or `full/`. Cached files undergo the same verification as downloads.

The Docker client copies the packages from the build container into the caller's output directory. The runtime container receives that directory read-only and unpacks each archive into a new path containing spaces. It launches each app from a working directory outside the bundle. See the [package layout and checks](../tests/distribution/README.md).
