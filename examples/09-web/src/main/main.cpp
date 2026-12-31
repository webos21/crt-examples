#include "local_page.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>

int main(int argc, char** argv) {
    if (argc == 1) return run_local_page(argv[0], false);
    if (argc == 2 && std::strcmp(argv[1], "--smoke") == 0) return run_local_page(argv[0], true);
    std::fputs("Usage: web [--smoke]\n", stderr);
    return EXIT_FAILURE;
}
