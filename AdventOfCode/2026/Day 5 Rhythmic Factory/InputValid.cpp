#include "InputValid.h"

std::string Input::text(const std::string& prompt) {
    std::string value;

    std::cout << prompt;
    std::getline(std::cin >> std::ws, value);

    return value;
}

