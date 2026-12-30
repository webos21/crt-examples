# CI workflows

| Planned workflow | Coverage |
| --- | --- |
| `examples-ci.yml` | Verify the public release inputs, then independently build, test, and run implemented feature examples. Start with Linux/x86_64. |
| `showcase-ci.yml` | Build and smoke-test the Showcase, then add native GUI and package relocation jobs when the corresponding runners and packaging path are available. |

The workflows will share the [acceptance criteria](../../docs/acceptance/README.md) and report stable and candidate pins as separate jobs. Add YAML when the corresponding application and runnable checks land.
