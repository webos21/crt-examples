#include "greeting.h"

#include <stdio.h>
#include <stdlib.h>

int main(void) {
    if (puts(greeting()) == EOF || fflush(stdout) == EOF) {
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
