#include "greeting.h"

#include <cstdlib>
#include <iostream>

int main() {
    std::cout << greeting() << '\n';
    std::cout.flush();
    return std::cout ? EXIT_SUCCESS : EXIT_FAILURE;
}
