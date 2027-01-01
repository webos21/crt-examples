#include "worker_sum.h"

#include <stdlib.h>

int main(void) {
    unsigned total;
    for (unsigned run = 0; run < 3; ++run) {
        if (!sum_on_workers(&total) || total != 10000) return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
