# Acceptance tests

These tests exercise installed public releases through the same entry points as an external application developer. Keep individual application tests in their owning projects. Use this directory for checks that operate across projects, tools, or environments.

| Directory | Coverage |
| --- | --- |
| [smoke](smoke/README.md) | Fast build, test, and launch checks |
| [integration](integration/README.md) | SDK relocation, native GUI, and VSIX workflows |
| [distribution](distribution/README.md) | Offline Linux/x86_64 replay of relocated example and Showcase packages |

[Acceptance criteria and evidence](../docs/acceptance/README.md)
