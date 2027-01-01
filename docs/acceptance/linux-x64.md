# Linux x86_64 native acceptance

Replay date: 2027-01-02. Repository commit `9610594`, CRT-CLI `v0.7.0+linux.x64`, Dev SDK `v0.6.0+linux.x64`, and Full SDK `v0.6.0+full.linux.x64.2`, with the digests in the [acceptance pins](../../scripts/acceptance-pins.json).

Host: physical machine, Ubuntu 26.04.1 LTS x86_64 (Linux 7.0.0-56-generic), Ubuntu Clang/LLD/LLVM 21.1.8, GNOME on Wayland, Intel UHD Graphics 630 with Mesa 26.2.4.

## Headless

The [native driver](../../scripts/README.md) ran from the checkout with an isolated `HOME`, an empty SDK store, and fresh project copies. The release inputs came from a local cache of earlier downloads. The driver checked the pinned digests and detached signatures.

```sh
python3 scripts/verify-examples.py native --host linux-x64 --llvm-bin /usr/lib/llvm-21/bin \
  --release-cache "$release_cache" --output "$output"
```

The command exited `0`. All nine examples and the Showcase built, passed their project tests, and passed their launch check. The Web and Showcase smoke runs each reported worker shutdown in 549 ms.

## Desktop launch

Graphics, Media, UI, Web, and the Showcase were built from separate copies with the same inputs. Each was started with `crt-cli run` without `--smoke` in the Wayland session, observed for 12 seconds, and then terminated by signal. All five were still running at the end of that interval.

| Project | Observed output |
| --- | --- |
| Graphics | `presented 640x360 (GPU backend 3)` (Vulkan) |
| Media | `end of file, presented=48 dropped=0` |
| UI | `presented 420x236, count=0` |
| Web | Local page title and background pixel verified. `crtweb_host`, `WebProcess`, and `NetworkProcess` were present. |
| Showcase | Graphics, MediaView, and WebView composed, `source=file`, media EOF at `frames=96`. The three Web workers were present. |

No worker process remained after termination.

### Interactive run

The same builds were then started one at a time, operated by the user at the desk, and closed with `Alt+F4`. The windows had no title bar or close button in this GNOME Wayland session. Each command exited `0`. The results below come from the application logs and process observation.

| Project | Observed result |
| --- | --- |
| Graphics | One `640x360` Vulkan frame, then `window closed`. Resize was not attempted during this logged run. |
| Media | `presented=48 dropped=0` at end of file, then `window closed`. |
| UI | The count went from `0` to `3` through input, then `window closed`. |
| Web | Page verified and all three workers observed. The worker shut down in 561 ms and no worker process remained. |
| Showcase | Media pause, restart, and pause were logged. All three workers were observed, shutdown took 539 ms, and no worker process remained. |

The user reported that the on-screen content was normal. The user later confirmed that window resize works; no resized frame was logged for that check. No screenshots were captured, and the logs do not distinguish pointer from keyboard activation.

## Not run

- Relocated package replay: Docker is not installed on this host. The [hosted replay](ex-05-distribution.md#github-actions) is the recorded result for that check.
- HTTP media playback in the Showcase and the VSIX workflow.
