# 02 · Hello C++

A standalone C++17 application for Dev SDK 0.6.0. The `greeting` static library returns a `std::string` across a translation-unit boundary and `hello-cpp` writes it through `std::cout`. `greeting-test` links the same library and checks the value. The build exercises the Dev SDK's libc++ headers, static library, and ABI.

Install the signed CRT-CLI 0.7.0 and Dev SDK 0.6.0 for your host using the [setup guide](../../docs/getting-started.md). The [EX-01 release pins](../../docs/acceptance/ex-01-hello.md#release-pins) identify the exact inputs for Linux/x86_64 and macOS/ARM64.

Run these commands from this directory. Replace the placeholders with the SDK content identity and absolute tool paths from the guide.

```text
crt-cli build --project . --sdk <sdk-content-sha256> --cc <clang> --cxx <clang++> --linker <linker> --ar <archiver>
crt-cli test --project .
crt-cli run --project .
```

The test and application exit with status `0` on success. The application prints `Hello from CRT C++!`.
