#include <iostream>

#include "api.hpp"

int main() {
    try {
        std::cout << safeDivide(1.0, 0.0) << std::endl;
    } catch (const std::exception &e) {
        // The try/catch makes the exe reference _Unwind_Resume too.
        std::cerr << "caught: " << e.what() << std::endl;
    }
    return 0;
}
