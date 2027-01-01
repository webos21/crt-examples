#include "round_trip.h"

#include <stdlib.h>

int main(void) {
    return filesystem_round_trip() ? EXIT_SUCCESS : EXIT_FAILURE;
}
