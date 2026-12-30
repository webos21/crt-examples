# Acceptance tests

These tests exercise installed public releases through the same entry points as an external application developer. Keep individual application tests in their owning projects. Use this directory for checks that operate across projects, tools, or environments.

| Directory | Planned coverage |
| --- | --- |
| [smoke](smoke/README.md) | Fast build, test, and launch checks |
| [integration](integration/README.md) | SDK relocation, native GUI, and VSIX workflows |
| [distribution](distribution/README.md) | Moved app packages and runtime dependency checks |

[Acceptance criteria and evidence](../docs/acceptance/README.md)
