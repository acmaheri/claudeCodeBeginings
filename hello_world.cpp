#include <iostream>
#include <string>

std::string greet() {
    return "Hello, World!";
}

#ifndef TESTING
int main() {
    std::cout << greet() << std::endl;
    return 0;
}
#endif
