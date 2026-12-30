#include "greeting.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void) {
    const char *actual = greeting();
    if (strcmp(actual, "Hello from CRT C!") != 0) {
        fprintf(stderr, "Unexpected greeting: %s\n", actual);
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
