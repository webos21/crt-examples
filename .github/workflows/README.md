# CI workflows

[Examples CI](examples-ci.yml) verifies all nine independent examples. [Showcase CI](showcase-ci.yml) verifies the integrated app. Both call the same [replay workflow](verify-suite.yml) with their suite and use the [local verification driver](../../scripts/README.md).

| Native host | Runner | Coverage |
| --- | --- | --- |
| Linux x86_64 | `ubuntu-24.04` | Build, test and smoke run, then offline replay of relocated packages |
| Linux ARM64 | `ubuntu-26.04-arm` | Build, test, and smoke run |
| macOS ARM64 | `macos-15` | Build, test, and smoke run |
| Windows x64 | `windows-2022` | Build, test, and smoke run |
| Windows ARM64 | `windows-11-arm` | Build, test, and smoke run |

The workflows start on pushes to `main`, pull requests, and manual dispatch. Markdown files and files under `docs/` count as documentation. A proven documentation-only diff skips the native matrix and both suite gates report success. A manual dispatch, an unavailable diff, or any other changed path runs the matrix. Source-to-docs renames count both paths. Each suite's CI gate requires the full matrix to succeed when a build is required.

The Linux x86_64 jobs upload package archives, SHA-256 files, and relocation logs. The other jobs upload SDK selections, tests, and smoke results for their native host. The hosted smoke paths run without a desktop session. [Acceptance criteria](../../docs/acceptance/README.md) · [Verified coverage](../../docs/compatibility.md)
