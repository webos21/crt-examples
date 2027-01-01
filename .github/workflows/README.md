# CI workflows

| Workflow | Coverage |
| --- | --- |
| [`examples-ci.yml`](examples-ci.yml) | Verify and install the public Linux/x86_64 Dev and Full SDKs, then build, test, package, and replay all nine examples. |
| [`showcase-ci.yml`](showcase-ci.yml) | Verify and install the public Linux/x86_64 Full SDK, then build, test, package, and replay the Showcase and its Web workers. |

Both workflows run on pushes to `main`, pull requests, and manual dispatch. They use the same [verification driver](../../scripts/README.md) as local replays and upload the per-app archives, checksums, and acceptance logs. They run the stable release pins with a runtime-only, offline relocation check. [Acceptance criteria](../../docs/acceptance/README.md)

Both hosted workflows passed at `2fddd85`, including the package replay and artifact upload steps for the original six examples and Showcase. [Hosted runs and artifacts](../../docs/acceptance/ex-05-distribution.md#github-actions) · [Expanded Examples suite replay](../../docs/acceptance/dev-core-examples.md)
