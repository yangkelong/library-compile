#include "api.hpp"

#include <stdexcept>

double safeDivide(double a, double b) {
    if (b == 0.0) {
        // Throwing pulls _Unwind_Resume from libgcc_eh.a into the binary.
        throw std::runtime_error("division by zero");
    }
    return a / b;
}
