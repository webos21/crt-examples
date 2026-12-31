# Verification scripts

Run `verify-examples.py` with Python 3 and Docker. The driver uses two Linux/x86_64 containers and writes the app archives, SHA-256 files, build results, and relocation log to an empty output directory. The build results include each project's resolved SDK lock, test outcomes, and launch output.

```sh
python3 scripts/verify-examples.py verify --output /tmp/crt-acceptance
```

Use `--suite examples` for the six implemented feature examples or `--suite showcase` for the integrated app. The default suite runs both. The internal `build` and `replay` phases run inside the builder and runtime containers respectively.

The builder downloads the exact releases in [acceptance-pins.json](acceptance-pins.json), checks the CLI archive and checksum list and each SDK archive, release manifest, and toolchain contract against their detached signatures, and verifies the installed SDKs. It builds every project in a fresh copy, moves the installed SDK store, and repeats the builds with the existing project locks before testing and packaging. [Publisher key and signature format](https://github.com/webos21/crt/blob/main/docs/security/publisher_signing.md)

To replay with pre-downloaded inputs, pass `--release-cache /path/to/cache`. Place the CLI archive, signed checksum list, and their signatures under `cli/`. Place each SDK's archive, release manifest, toolchain contract, and their signatures under `dev/` or `full/`. Cached files undergo the same verification as downloads.

The Docker client copies the packages from the build container into the caller's output directory. The runtime container receives that directory read-only and unpacks each archive into a new path containing spaces. It launches each app from a working directory outside the bundle. See the [package layout and checks](../tests/distribution/README.md).
