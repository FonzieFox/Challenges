#ifndef INPUTVALID_H
#define INPUTVALID_H

#include <iostream>

class Input {
public:
    template <typename T>
    static T read(const std::string& prompt) {
        T value;

        while (true) {
            std::cout << prompt;
            if (std::cin >> value) return value;

            std::cout << "Niepoprawna wartosc. Sprobuj ponownie.\n";
            std::cin.clear();
            std::cin.ignore(1000, '\n');
        }
    }

    static std::string text(const std::string& prompt);
};

#endif
