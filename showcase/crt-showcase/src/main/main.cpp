#include "showcase.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>

int main(int argc, char** argv) {
    if (argc == 1) return run_showcase(argv[0], nullptr, false);
    if (argc == 2 && std::strcmp(argv[1], "--smoke") == 0) return run_showcase(argv[0], nullptr, true);
    if (argc == 3 && std::strcmp(argv[1], "--stream") == 0) {
        return run_showcase(argv[0], argv[2], false);
    }
    std::fputs("Usage: crt-showcase [--smoke | --stream URL]\n", stderr);
    return EXIT_FAILURE;
}
