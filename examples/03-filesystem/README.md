# 03 · Filesystem

A Dev SDK program that creates a private directory with `mkdtemp`. It writes a binary file containing a NUL and `0xff`, reads it back, checks the bytes and end of file, and finds the file with `readdir`. It removes the file and directory before reporting success.

The temporary directory is created under `TMPDIR` when set, or the CRT's default temporary directory. Run from this project directory after installing CRT-CLI 0.7.0 and Dev SDK 0.6.0. Use the SDK content SHA-256 and host tool paths from your [Quick Start](../../docs/getting-started.md).

```text
crt-cli build --project . --sdk <sdk-content-sha256> --cc <clang> --cxx <clang++> --linker <linker> --ar <archiver>
crt-cli test --project .
crt-cli run --project .
```

`round-trip-test` exercises the same operation as the app, including a check that the temporary path is gone. A successful run prints `filesystem: bytes, directory listing and cleanup verified`. [Acceptance results](../../docs/acceptance/dev-core-examples.md)
