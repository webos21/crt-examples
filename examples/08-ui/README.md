# 08 · UI

Opens a native counter window with `crtui` text and a button. `crtgfx` forwards native pointer and key events through the CRTUI adapter. The button's activation callback updates the count label, and `crtui` renders the updated widget tree into the window's software framebuffer.

Install CRT-CLI 0.7.0 and Full SDK 0.6.0 serial 2 for your host. [Setup guide](../../docs/getting-started.md) · [EX-02 release pins](../../docs/acceptance/ex-02-graphics-ui.md#release-pins)

Run from this directory with the pinned SDK content SHA-256 and absolute host tool paths.

```text
crt-cli build --project . --sdk <sdk-content-sha256> --cc <clang> --cxx <clang++> --linker <linker> --ar <archiver>
crt-cli test --project .
crt-cli run --project .
```

In the native window, click **Add one** and then press **Enter** with the button focused. The label should advance from `Count: 0` to `Count: 1` and then `Count: 2`. Close the window to exit. The headless `counter-test` feeds pointer and Enter events to the same adapter and checks activation and repainting of the label.
