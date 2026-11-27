#include <iostream>
#include "calc.h"
int main(int argc, char const *argv[]) {
    int a = 2, b = 4;
    std::cout << "a:" << a << " b:" << b << " a + b" << add(a, b) << std::endl;
    std::cout << "a:" << a << " b:" << b << " a - b" << sub(a, b) << std::endl;
    std::cout << "a:" << a << " b:" << b << " a * b" << mult(a, b) << std::endl;
    return 0;
}
