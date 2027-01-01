# Agent development guidelines

Read the [documentation index](docs/README.md), [TODO](TODO.md), and the relevant acceptance record before changing an example or its verification.

Use public SDK releases and the published CRT-CLI. Keep projects independently buildable and commit portable unresolved locks. Record the exact host, inputs, commands, and observed outcomes in the relevant acceptance document. Keep resolved locks, native outputs, and downloaded assets out of the checkout.

Keep the active queue in TODO and dated completed work in HISTORY. Summarize completed months in the [history archive](docs/history/README.md) and link the source commits. Refresh STATUS when explicitly requested. Keep the root README user-facing and link to the document that owns each detail.

Use the affected suite's documented replay for source or CI changes. Record headless, desktop, and relocation results separately. Document only observed passes and retain the limitations for the tested host.
