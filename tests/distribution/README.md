# Distribution tests

Use [the verification driver](../../scripts/README.md) to build and replay the Linux/x86_64 app archives. CRT-CLI 0.7.0 provides the builds, tests, and SDK-store launches. The repository's driver stages the runtime files and creates the archives.

Each archive contains a `run` launcher, the primary application under `libexec/app/`, its bundled `assets/` where applicable, the project license, SDK notices, and release provenance. The Web example and Showcase also include the SDK's private Web worker tree, its linked libraries under `lib/` including `libcrtweb.so`, font configuration, fonts, and Web records. The launcher derives the worker paths from the installed bundle location.

To try a package on a compatible Ubuntu host, check its `.tar.gz.sha256`, extract the archive into a fresh directory, and invoke its launcher by path. For the five GUI projects, append `--smoke` to use the headless path. The five Dev SDK examples replay with their default arguments.

```sh
sha256sum -c 09-web.tar.gz.sha256
bundle_root=$(mktemp -d)
tar -xzf 09-web.tar.gz -C "$bundle_root"
"$bundle_root/09-web/run" --smoke
```

| Package | Observable replay |
| --- | --- |
| Hello C and C++ | Expected greeting and exit status |
| Filesystem | Binary round-trip, directory entry, and temporary path removal |
| Threading | Four joined workers and the mutex-protected sum of 10,000 |
| Network | HTTP `200`, exact body, and a client timeout against the bundled loopback fixture |
| Graphics | Reference pixels in the Skia scene |
| Media | All 48 fixture frames decoded with the expected image transition and EOF |
| UI | Pointer and keyboard input update the counter and repaint its label |
| Web | Bundled HTML load, title, background pixel, and Web worker shutdown |
| Showcase | Integrated artwork, MediaView and WebView pixels, transport controls, and Web worker shutdown |

The replay disables external networking and runs with the SDK, compiler, and source checkout absent. The network example uses the container's loopback interface. For the Web bundles the replay observes the packaged `crtweb_host`, `WebProcess`, and `NetworkProcess` while the app runs, then checks that their PIDs are gone. The Linux host provides its loader and the Vulkan, Wayland client, xkbcommon, and VA-API libraries. Launching the GUI uses a desktop session with Wayland and, for the Graphics and Showcase packages, a Vulkan driver.
