# External SDK acceptance

## Results

- [EX-01 · Hello C and C++](ex-01-hello.md) records independent Dev SDK builds, tests, and runs on Linux/x86_64 and macOS/ARM64.
- [EX-02 · Graphics and UI](ex-02-graphics-ui.md) records Full SDK builds and headless tests on both hosts and native window rendering, resize, and input on macOS/ARM64.
- [EX-03 · Media and Web](ex-03-media-web.md) records Full SDK builds and headless tests, local media playback, local WebView rendering, and worker shutdown.
- [EX-04 · CRT Showcase](ex-04-showcase.md) records integrated graphics, native controls, MediaView, and WebView with local and HTTP media playback.
- [EX-05 · External distribution](ex-05-distribution.md) records the initial
  seven-package replay and the later Linux/x86_64 hosted relocation of all
  nine examples and the Showcase, with links to runs and artifacts.
- [Filesystem, threading, and network](dev-core-examples.md) records the three additional Dev SDK builds and launches on Linux/x86_64 and macOS/ARM64, plus the expanded nine-example package replay.
- [Linux x86_64 native acceptance](linux-x64.md) records a physical Ubuntu host replay and the desktop launch output.
- [Windows x64 acceptance](windows-x64.md) records the local replay and the GPU and Web worker diagnostics.
- [Five-host CI acceptance](native-ci.md) records the hosted native matrix and the change classification checks.

## Criteria

Start on Linux/x86_64 using the [public release baseline](../compatibility.md). Run from a clean checkout of `crt-examples` with a fresh SDK store and isolated project outputs. The runner must be able to exercise the projects with the producer source and build trees absent.

| Check | Pass criteria |
| --- | --- |
| Release inputs | Verify the exact host and release identities, required detached signatures, and pinned digests for the CLI, SDK assets, and any Host Tools or VSIX used by the job. |
| Independent build | Each project selects its reviewed SDK and builds by itself with the released CLI, public headers and libraries, and the declared external toolchain. Repeat after installing the same SDK at a different path. |
| Headless run | Assert exit status, expected output or state, and bounded process cleanup using the project's documented smoke scenario. |
| Native GUI run | On a suitable desktop session, verify that the window and expected content are visible, input changes application state, and closing the window ends the process. Record graphics, media, and Web behaviors exercised during the session. |
| Released VSIX | In a clean editor profile, open the example as a project folder, confirm the selected CLI and SDK, exercise Build and Run, and check compilation database export and clangd for the Showcase. |
| Distribution | Stage the application with its declared runtime dependencies, resources, and notices. Move the package to a clean runtime environment and repeat a functional scenario with the source, SDK, and build paths unavailable. |

The [Linux distribution replay](../../tests/distribution/README.md) documents the package contents, launch method, host prerequisites, and functional checks. The SDK-store launch and the relocated runtime launch are recorded by separate phases of the driver.

Record one result per project, host, and test mode. Include the repository commit, exact release tags and digests, OS and architecture, compiler and OS SDK versions, commands, observed output or interaction, and a log or run link. Report passed, failed, skipped, or untested, with the reason for skips. Record stable and release-candidate runs independently. Update [compatibility](../compatibility.md) when repository evidence is available.
