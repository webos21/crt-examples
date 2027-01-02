# Work queue

Keep the current and planned work here. Record validated changes in [HISTORY](HISTORY.md) and put commands and measured outcomes in the owning [acceptance record](docs/acceptance/README.md). Refresh [STATUS](STATUS.md) on request.

## Planned

- [ ] Adopt a signed Full SDK containing the Windows WebView font fix after
  [CRT FONT-01](https://github.com/webos21/crt/blob/main/TODO.md#windows-webview-fonts).
  Preserve the released serial-2 pins until the replacement is qualified
  and replay the [second-host case](docs/acceptance/windows-x64.md#webview-text-diagnosis).
- [ ] Add a heading-glyph pixel check to Web and Showcase smoke coverage.
  Verify that it detects the missing-text control and passes with the fixed
  SDK; title and background pixels alone are insufficient.
- [ ] Reproduce the first Windows x64 host's
  [D3D12 adapter selection](docs/acceptance/windows-x64.md#gpu-device-selection)
  and [Web host abort](docs/acceptance/windows-x64.md#web-host-termination)
  separately. Do not treat the font fix or a headless pass as closure.
