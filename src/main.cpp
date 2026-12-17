#include <iostream>

#include "toydetector/version.hpp"

int main() {
    std::cout << "ToyDetector v" << td::version() << '\n';
    return 0;
}
