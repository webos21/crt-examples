# EX-05 · External distribution acceptance

## Results

The 2026-12-31 replay used an Ubuntu 26.04.1 LTS x86_64 container on macOS/ARM64, with Clang, LLD, and LLVM 21.1.8. The repository inputs were commit `13e4edc` and the local EX-04 and EX-05 changes. The builder downloaded CRT-CLI 0.7.0, Dev SDK 0.6.0, and Full SDK 0.6.0 serial 2 directly from their public releases and verified the [pinned digests and release identities](../../scripts/acceptance-pins.json).

| Project | SDK | Build, test, and package | Headless replay after relocation |
| --- | --- | --- | --- |
| `01-hello-c` | Dev | Passed | C greeting and exit `0` |
| `02-hello-cpp` | Dev | Passed | C++ greeting and exit `0` |
| `06-graphics` | Full | Passed | Reference scene pixels verified |
| `07-media` | Full | Passed | 48 fixture frames decoded with the expected colors and EOF |
| `08-ui` | Full | Passed | Pointer and Enter activation updated the counter and repainted its label |
| `09-web` | Full | Passed | Local page title and background pixel verified. All three observed Web worker PIDs exited. |
| `crt-showcase` | Full | Passed | Graphics, local MediaView playback, transport input, and WebView composition verified. All three observed Web worker PIDs exited. |

The full run verified the CLI project locks after rebuilding from the relocated SDK store. All seven archives passed SHA-256 verification and launched in the runtime-only container. The Web and Showcase apps reported Web worker shutdown in 563 ms and 582 ms respectively. Separate clean runs with `--suite examples` and `--suite showcase` also passed. The replay checks headless behavior on Linux. [Native Showcase results](ex-04-showcase.md)

## GitHub Actions

Both workflows passed on 2026-12-31 UTC at `2fddd85a0f88baac56ead66810265beaa4402846`. They ran on GitHub-hosted `ubuntu-24.04` runners using the pinned Ubuntu 26.04 x86_64 builder and runtime images. [Tested commit](https://github.com/webos21/crt-examples/commit/2fddd85a0f88baac56ead66810265beaa4402846)

| Workflow | Hosted result | Uploaded artifact |
| --- | --- | --- |
| [Examples CI](https://github.com/webos21/crt-examples/actions/runs/52902501629) | Passed · six relocated example packages. The Web example rendered its bundled page and all three observed workers exited. | [`crt-examples-linux-x86_64`](https://github.com/webos21/crt-examples/actions/runs/52902501629/artifacts/18302759543) |
| [Showcase CI](https://github.com/webos21/crt-examples/actions/runs/52902501740) | Passed · the relocated Showcase tested composition, playback controls, and the exit of all three observed Web workers. | [`crt-showcase-linux-x86_64`](https://github.com/webos21/crt-examples/actions/runs/52902501740/artifacts/18304721207) |

### Replay at `d062f88`

Both hosted workflows passed on 2027-01-01 UTC at `d062f8828e53562f0cbdf6f736b9388df4f4b4e5`. The runners packaged the apps and replayed them after relocation in an offline Linux/x86_64 runtime container. [Tested commit](https://github.com/webos21/crt-examples/commit/d062f8828e53562f0cbdf6f736b9388df4f4b4e5)

| Workflow | Hosted result | Uploaded artifact |
| --- | --- | --- |
| [Examples CI](https://github.com/webos21/crt-examples/actions/runs/53088425786) | Passed · all nine examples reported `PASS relocated`. | [`crt-examples-linux-x86_64`](https://github.com/webos21/crt-examples/actions/runs/53088425786/artifacts/18381580617) |
| [Showcase CI](https://github.com/webos21/crt-examples/actions/runs/53088425748) | Passed · the relocated Showcase ran successfully. `crtweb_host`, `WebProcess`, and `NetworkProcess` exited. | [`crt-showcase-linux-x86_64`](https://github.com/webos21/crt-examples/actions/runs/53088425748/artifacts/18380667926) |

## Replay

```sh
python3 scripts/verify-examples.py verify --suite all --output /tmp/crt-ex05-packages
```

The builder starts with an empty SDK store and uses the [Linux release pins](../../scripts/acceptance-pins.json) for CRT-CLI 0.7.0, Dev SDK 0.6.0 and Full SDK 0.6.0 serial 2. It verifies detached signatures, artifact hashes, the release manifests, and the installed SDK inventories. It then builds the independent projects, moves the SDK store, and rebuilds them with their existing project locks before testing and running them.

The packager stages the primary apps, assets, and notices. For Web and Showcase it includes the signed contract's shared CRTWeb library and the private Web worker tree. The archives preserve the relative symlinks into `lib/` and include their referenced SDK libraries. [Package layout and smoke checks](../../tests/distribution/README.md)

The runtime image has the host libraries and the replay driver. It receives the archives read-only, checks their SHA-256 values, extracts each package under a path containing spaces, and starts it from a separate working directory. Network access is disabled and the SDK store, compiler, source checkout, and original build outputs are absent. The two Web-enabled packages also verify the paths and exit of the three bundled worker processes.

The [Examples and Showcase workflows](../../.github/workflows/README.md) use the same driver and upload each app archive and checksum, the relocation log, and `build-results.json` with the resolved project locks and test outcomes.

The Examples suite now also covers filesystem, threading, and network. [Expanded suite acceptance](dev-core-examples.md)
