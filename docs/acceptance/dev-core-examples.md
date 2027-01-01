# Filesystem, threading, and network acceptance

The three projects use the signed public Dev SDK 0.6.0 (`dev`, `02-cxx`) and CRT-CLI 0.7.0. Both replays checked the publisher signatures, archive and manifest digests, and installed SDK inventory with the [Linux and macOS Dev pins](ex-01-hello.md#release-pins). Each project started from a separate source copy and its own unresolved `crt.lock`.

## Results

The 2027-01-01 UTC replay used commit `8908f2c` and the local changes for the three projects and expanded suite.

| Project | Linux/x86_64 build, test, run | macOS/ARM64 build, test, run | Linux relocated package check |
| --- | --- | --- | --- |
| [`03-filesystem`](../../examples/03-filesystem/README.md) | Passed | Passed | A binary file with a NUL and `0xff` round-tripped, appeared in the directory listing, and was removed with its temporary directory. |
| [`04-threading`](../../examples/04-threading/README.md) | Passed | Passed | Four threads joined and produced the expected mutex-protected sum of 10,000. |
| [`05-network`](../../examples/05-network/README.md) | Passed | Passed | The SDK's libcurl received HTTP `200` and the exact body, then reported `CURLE_OPERATION_TIMEDOUT` against a second loopback fixture. Both fixture threads exited. |

The Linux replay used Ubuntu 26.04.1 LTS x86_64 in Docker on ARM64, with Ubuntu Clang, LLD, and LLVM 21.1.8. The native macOS replay used macOS 27.2.1 ARM64, Apple Clang 21.0.0, Xcode `ld` and `ar`, and macOS SDK 27.2. The macOS SDK was installed into a temporary store and selected by its installed root and verified toolchain contract.

The macOS check also confirmed cleanup with a `TMPDIR` containing spaces, a nonzero exit for a missing `TMPDIR` directory, and successful simultaneous launches of the threading and network apps. The network executable linked to the SDK's static libcurl and had only `libSystem.B.dylib` as a dynamic dependency.

## Examples CI replay

```sh
python3 scripts/verify-examples.py verify --suite examples --output /tmp/crt-example-packages
```

The local run of the [Examples CI](../../.github/workflows/examples-ci.yml) command built nine projects, moved the SDK store, then rebuilt, tested, and packaged the projects without changing their resolved locks. The replay verified all nine archive checksums, unpacked the packages to a path containing spaces, and launched them from a separate directory. The network example used an ephemeral port on `127.0.0.1` with Docker `--network none`. The relocated binary supplied the HTTP fixture itself.

## Hosted Examples CI

On 2027-01-01 UTC, Examples CI passed at commit `3006992abdca65d0ad6432680ca39fc13e253597`. The GitHub-hosted `ubuntu-24.04` runner built, tested, and packaged all nine examples. Every archive launched successfully after relocation into the offline Linux/x86_64 runtime container. [Examples CI run](https://github.com/webos21/crt-examples/actions/runs/53082338406)

The uploaded artifact contains nine app archives and their SHA-256 files, `build-results.json`, and `relocation.log`. A download check confirmed all nine archive digests, successful test outcomes, and one `PASS relocated` entry per example. [Package artifact `crt-examples-linux-x86_64`](https://github.com/webos21/crt-examples/actions/runs/53082338406/artifacts/18377599732)

All nine examples passed again at `d062f88` alongside the Showcase. [Follow-up runs and artifacts](ex-05-distribution.md#replay-at-d062f88)
