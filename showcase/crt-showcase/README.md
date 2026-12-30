# CRT Showcase

Planned for EX-04 as a standalone reference application built with the public Full SDK. One source tree will combine a native window, a GPU-rendered scene, `crtui` widgets and input, streaming media in `MediaView`, and an embedded WebView. Use local fixtures for repeatable acceptance and document any optional network streams.

The application owns its version, resources, `crt.json`, `crt.lock`, and SDK pin. Build it through the released CRT-CLI using public SDK APIs from an isolated checkout. The release checks also cover rebuilding after the SDK is moved, opening and running the project in the published VSIX, and launching the relocated app package on a clean runtime host.

A desktop acceptance run should open the window, render the scene, play and control media, load the WebView, show a visible widget response to input, and close all application and worker processes. [Acceptance criteria](../../docs/acceptance/README.md)
