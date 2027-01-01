#include "loopback.h"

#include <stdio.h>
#include <stdlib.h>

int main(void) {
    if (!verify_loopback_http()) return EXIT_FAILURE;
    puts("network: loopback HTTP 200, body and timeout verified");
    return EXIT_SUCCESS;
}
