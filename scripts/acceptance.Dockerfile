FROM ubuntu:26.04@sha256:a8417def3fc37c2d8cf513fe69ef871d415a45a27847779fae461c5047710edd AS runtime
RUN apt-get update -qq \
    && apt-get install -y --no-install-recommends python3 libvulkan1 libwayland-client0 libxkbcommon0 libva2 libva-drm2 \
    && rm -rf /var/lib/apt/lists/*

FROM runtime AS builder
RUN apt-get update -qq \
    && apt-get install -y --no-install-recommends ca-certificates curl openssl clang lld llvm libc6-dev \
    && rm -rf /var/lib/apt/lists/*
