#include "loopback.h"

#include <stdlib.h>

int main(void) {
    return verify_loopback_http() ? EXIT_SUCCESS : EXIT_FAILURE;
}
