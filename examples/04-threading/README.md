# 04 · Threading

A Dev SDK program that starts four POSIX threads. Workers add `1`, `2`, `3`, and `4` to a shared total 1,000 times each. A `pthread_mutex_t` protects every addition. The main thread joins the workers before reading the sum and destroying the mutex.

Run from this project directory after installing CRT-CLI 0.7.0 and Dev SDK 0.6.0. Use the SDK content SHA-256 and host tool paths from your [Quick Start](../../docs/getting-started.md).

```text
crt-cli build --project . --sdk <sdk-content-sha256> --cc <clang> --cxx <clang++> --linker <linker> --ar <archiver>
crt-cli test --project .
crt-cli run --project .
```

`worker-sum-test` repeats the four-worker run three times and checks the sum each time. A successful app run prints `threading: four workers joined, sum=10000`. [Acceptance results](../../docs/acceptance/dev-core-examples.md)
