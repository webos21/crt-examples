# 05 · Network

A Dev SDK program that uses the SDK's static libcurl for an HTTP/1.1 request to `127.0.0.1`. The app starts its own fixture on an ephemeral port and checks that a `GET /health` returns status `200` and the exact `CRT loopback\n` body. A second fixture reads the request, withholds the response, and waits for libcurl to close the connection after its 750 ms timeout.

Run from this project directory after installing CRT-CLI 0.7.0 and Dev SDK 0.6.0. Use the SDK content SHA-256 and host tool paths from your [Quick Start](../../docs/getting-started.md).

```text
crt-cli build --project . --sdk <sdk-content-sha256> --cc <clang> --cxx <clang++> --linker <linker> --ar <archiver>
crt-cli test --project .
crt-cli run --project .
```

`loopback-test` checks both exchanges and joins each fixture thread after the client finishes. The same localhost checks run when Examples CI replays the moved app in its offline container. A successful run prints `network: loopback HTTP 200, body and timeout verified`. [Acceptance results](../../docs/acceptance/dev-core-examples.md)
