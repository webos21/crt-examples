# Five-host CI acceptance

The initial hosted replay used commit `6fdc13d`, released CRT-CLI 0.7.0, and the signed Dev and Full SDK 0.6.0 host inputs. Each matrix job selected its own SDK content and toolchain identities from the [CI pins](../../scripts/acceptance-pins.json). [Examples CI](https://github.com/webos21/crt-examples/actions/runs/53154737006) · [Showcase CI](https://github.com/webos21/crt-examples/actions/runs/53154740643)

| Host | Examples | Showcase |
| --- | --- | --- |
| Linux x86_64 | Passed, including offline package replay | Passed, including offline package replay |
| Linux ARM64 | Native build, test, and smoke passed | Native build, test, and smoke passed |
| macOS ARM64 | Native build, test, and smoke passed | Native build, test, and smoke passed on the second attempt |
| Windows x64 | Native build, test, and smoke passed | Native build, test, and smoke passed |
| Windows ARM64 | Native build, test, and smoke passed | Native build, test, and smoke passed |

Both final CI gates passed. GitHub cancelled the first Showcase macOS job while it was waiting for an ARM64 runner. Re-running that job and its dependent gate on the same commit passed with the other four host results retained. [First macOS attempt](https://github.com/webos21/crt-examples/actions/runs/53154740643/job/164601771358) · [Passing macOS retry](https://github.com/webos21/crt-examples/actions/runs/53154740643/job/164607366610)

The Windows CI jobs ran headlessly on hosted runners. The [physical Windows x64 replay](windows-x64.md) records that machine's separate GPU and Web results. Relocated package replay on CI remains the Linux x86_64 check.

## Change classification

Local Git fixtures verified both push and pull request documentation-only diffs, a mixed source and documentation change, a source file moved into `docs/`, missing push history, an empty diff, and manual dispatch. Only the documentation-only push and pull request skipped builds. Local gate checks also verified that a failed, cancelled, or skipped required matrix fails the gate. The hosted manual runs exercised the full-matrix path. [Workflow and gate](../../.github/workflows/README.md)

## Documentation-only push check

Push a documentation-only commit separately from any code or workflow changes. Open the Examples and Showcase runs for that commit and check that `changes` succeeds, `Native` is skipped, and `CI gate` succeeds. The gate log should report `classification=success build=false native=skipped`.

Commit `839c3df` changed only this Markdown file and was pushed separately to `main`. In both workflows, `changes` succeeded, `Native` was skipped without allocating a build runner, and `CI gate` succeeded. Both gate logs recorded `classification=success build=false native=skipped`. [Examples CI](https://github.com/webos21/crt-examples/actions/runs/53159786361) · [Showcase CI](https://github.com/webos21/crt-examples/actions/runs/53159786256)

The follow-up documentation-only push at `a17a90e` reproduced the result. Examples and Showcase each skipped `Native` without allocating a build runner and passed the final `CI gate` with `classification=success build=false native=skipped`. [Examples CI](https://github.com/webos21/crt-examples/actions/runs/53161197561) · [Showcase CI](https://github.com/webos21/crt-examples/actions/runs/53161197600)
