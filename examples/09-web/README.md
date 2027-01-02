# 09 · Web

Loads [a bundled HTML page](assets/index.html) into the public CRT WebView and presents the worker's frames in a native window. CRT-CLI supplies the packaged Web runtime, and the HTML and CSS are local. The example requests WebView shutdown when the window closes.

Install CRT-CLI 0.7.0 and Full SDK 0.6.0 serial 2. [Setup guide](../../docs/getting-started.md) · [Exact release pins](../../docs/acceptance/ex-02-graphics-ui.md#release-pins)

From this directory, substitute the SDK content SHA-256 and absolute tool paths.

```text
crt-cli build --project . --sdk <sdk-content-sha256> --cc <clang> --cxx <clang++> --linker <linker> --ar <archiver>
crt-cli test --project .
crt-cli run --project .
```

In the window, look for the **Local CRT WebView** heading and the **Offline page** label. Close the window to shut down the worker. The headless `page-test` uses the same bundled page and real Web runtime, checks a successful load, the document title, and the background pixel, and checks that WebView shuts down before its forced-stop timeout.

The headless test does not verify rendered glyphs. Windows x64 with the
published serial-2 SDK passed that test on the second host but showed no
WebView text on the desktop. See the
[font diagnosis and unpublished fix](../../docs/acceptance/windows-x64.md#webview-text-diagnosis).
