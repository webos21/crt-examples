# Contributing to CRT Examples

Examples, documentation fixes, and host verification reports are welcome. Each app is a public SDK consumer that can build from its own directory with the released CRT-CLI. Use the [Quick Start for your OS](docs/getting-started.md) and check the [verified coverage](docs/compatibility.md#verified-coverage) before choosing a project or host to work on.

## Submit a change

1. Fork the repository, create a topic branch, and keep the pull request focused on one example, documentation change, or acceptance improvement.
2. Use the public SDK headers and libraries through the example's own `crt.json` and `crt.lock`. Keep a CLI-generated unresolved lock in the repository. Keep the resolved lock, machine-specific SDK configuration, and build outputs local. Use small bundled fixtures with documented provenance and permission to redistribute. [Project pin policy](docs/compatibility.md#project-pins)
3. Run the affected project's documented `build`, `test`, and `run` commands. For a native UI change, record the window, the input or playback behavior exercised, and what happened at shutdown. For a distribution change, run the corresponding Linux replay below.
4. Open a pull request against `main`. Include the host OS and architecture, CLI and SDK release tags, exact commands, and observed results. Attach a screenshot for visible changes and link any acceptance logs that support a compatibility claim. [Acceptance criteria](docs/acceptance/README.md)

From the repository root, run the suite that covers your change. Use `--suite all` for verification driver changes. Each command takes an empty output directory.

```sh
python3 scripts/verify-examples.py verify --suite examples --output /tmp/crt-example-packages
python3 scripts/verify-examples.py verify --suite showcase --output /tmp/crt-showcase-packages
git diff --check
```

The pull request workflows run the same driver across the five native host pairs. Linux x86_64 uploads app archives, checksums, and a relocation log. The other hosts upload native verification results. Documentation-only changes skip the native build jobs. [CI workflows](.github/workflows/README.md)

## Report an issue or host result

For a sample, documentation, or repository CI issue, open an issue in `crt-examples` with the project and commit, OS and architecture, CLI and SDK release tags and content identity, compiler or editor versions, steps to reproduce, and the expected and observed result. Include the smallest relevant log. For a host coverage report, identify which of build, test, desktop launch, Web worker shutdown, package replay, and VSIX you exercised. [crt-examples issues](https://github.com/webos21/crt-examples/issues)

| Area | Repository |
| --- | --- |
| CRT APIs, SDK contents, renderer or Web worker behavior | [CRT issues](https://github.com/webos21/crt/issues) |
| SDK installation, build/link selection, or `crt-cli run` | [CRT-CLI issues](https://github.com/webos21/crt-cli/issues) |
| VS Code tasks, project discovery, or clangd integration | [CRT for VS Code issues](https://github.com/webos21/crt-vscode/issues) |

Repository-owned code and documentation use [Apache-2.0](LICENSE). Preserve applicable notices when contributing assets or redistributing SDK components.
