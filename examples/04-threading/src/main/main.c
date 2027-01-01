#include "worker_sum.h"

#include <stdio.h>
#include <stdlib.h>

int main(void) {
    unsigned total;
    if (!sum_on_workers(&total)) return EXIT_FAILURE;
    if (total != 10000) {
        fprintf(stderr, "threading: expected 10000, got %u\n", total);
        return EXIT_FAILURE;
    }
    printf("threading: four workers joined, sum=%u\n", total);
    return EXIT_SUCCESS;
}
