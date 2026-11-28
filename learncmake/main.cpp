#include <iostream>
#include "head.h"
int main(int argc, char const *argv[]) {
    int a = 4, b = 2;
    std::cout << "a = 4, b = 2" << std::endl;
    std::cout << "a + b = " << add(a, b) << std::endl;
    std::cout << "a - b = " << sub(a, b) << std::endl;
    std::cout << "a * b = " << divi(a, b) << std::endl;
    std::cout << "a / b = " << mult(a, b) << std::endl;
    return 0;
}
