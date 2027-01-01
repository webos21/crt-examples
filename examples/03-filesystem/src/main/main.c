#include "round_trip.h"

#include <stdio.h>
#include <stdlib.h>

int main(void) {
    if (!filesystem_round_trip()) return EXIT_FAILURE;
    puts("filesystem: bytes, directory listing and cleanup verified");
    return EXIT_SUCCESS;
}
