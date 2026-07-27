#include <iostream>
#include "myMathWrapper.hpp"

int myPrint(int a, int b) {
    int result = myAdd(a, b);
    std::cout << "myAdd(" << a << ", " << b << ") = " << result << std::endl;
    return result;
}
