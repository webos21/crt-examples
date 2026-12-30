#include "greeting.h"

#include <cstdlib>
#include <iostream>

int main() {
    const std::string actual = greeting();
    if (actual != "Hello from CRT C++!") {
        std::cerr << "Unexpected greeting: " << actual << '\n';
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
