#include "Kalkulator.h"


Liczba::Liczba(const std::string &number, const unsigned char base) {
    if (number.empty()) {
        *this = Liczba(base);
        return;
    }
    this->base = base;
    const std::vector<unsigned char> newDigits = toDigits(number);
    if (isNumberInBase(number, base)) {
        digits = newDigits;
        return;
    }
    if (isNumberInBase(number, 10)) {
        digits = toBaseNumber(newDigits, 10, base);
        return;
    }
    std::cout << "Podany numer nie jest w systemie dziesiętnym ani docelowym!\n";
    unsigned char oldBase = static_cast<unsigned char>(Input::read<unsigned int>("Podaj system numeru (0 for auto): "));
    if (oldBase == 0) {
        oldBase = findBase(newDigits);
        std::cout << "Przydzielono system numeru: " << oldBase << "\n";
    }
    digits = toBaseNumber(newDigits, oldBase, base);
}

unsigned char Liczba::findBase(const std::vector<unsigned char>& digits) {
    if (digits.empty()) return 0;
    const size_t length = digits.size();
    unsigned char maxDigit = digits[0];
    for (size_t i = 1; i < length; i++) {
        if (digits[i] > maxDigit) maxDigit = digits[i];
    }
    unsigned char availableBase = 2;
    while (availableBase < maxDigit) {
        availableBase += 2;
    }
    return availableBase;
}

Liczba::Liczba(const std::vector<unsigned char> &number, const unsigned char base) {
    this->base = base;
    const size_t length = number.size();
    digits.resize(length);
    for (size_t i = 0; i < length; i++) digits[i] = number[i];
}

std::string Liczba::readNumber(const unsigned char base) {
    std::cout << "dozwolone znaki: ";
    for (unsigned char i = 0; i < base; i++)
        std::cout << digitToChar(i) << " ";
    std::string number = Input::text("Podaj numer: ");
    std::transform(number.begin(), number.end(), number.begin(), ::toupper);
    do {
        const size_t index = number.find_first_of(SEPARATORS);
        if (index == std::string::npos) break;
        number.erase(index, 1);
    } while (true);
    while (!isNumberInBase(number, base)) {
        std::cout << "Wprowadzono niedozwolony znak!" << "\n";
        number = Input::text("Podaj numer: ");
    }
    return number;
}

std::vector<unsigned char> Liczba::getNumber() const { return this->digits; }

std::ostream& operator<<(std::ostream& os, const Liczba& liczba) {
    if (liczba.base > 36) {
        os << "#OVERBASE";
        return os;
    }
    os << Liczba::toString(liczba.getNumber());
    return os;
}

bool Liczba::isNumberInBase(const std::string& number, const unsigned char base) {
    std::string allowedChars = " ";

    for(unsigned char i = 0; i < std::min(10, static_cast<int>(base)); i++)
        allowedChars += static_cast<char>('0' + i);
    for(unsigned char i = 10; i < base; i++)
        allowedChars += static_cast<char>('A' + i - 10);
    return number.find_first_not_of(allowedChars + SEPARATORS) == std::string::npos;;
}

std::string Liczba::toString(const std::vector<unsigned char>& digits) {
    std::string result;
    result.resize(digits.size());
    for (unsigned int i = 0; i < digits.size(); i++) result[i] = static_cast<char>(digitToChar(digits[i]));
    return result;
}
std::string Liczba::toString() const { return toString(this->digits); }

std::vector<unsigned char> Liczba::toDigits(const std::string& number) {
    const size_t length = number.length();
    std::vector<unsigned char> newDigits;
    newDigits.resize(length);
    for (size_t i = 0; i < length; i++) {
        const unsigned char c = static_cast<unsigned char>(std::toupper(number[i]));
        if (c >= '0' && c <= '9') newDigits[i] = c - '0';
        else newDigits[i] = c - 'A' + 10;
    }

    return newDigits;
}


std::vector<unsigned char> Liczba::toBaseNumber(const unsigned char targetBase) const {
    return toBaseNumber(this->digits, this->base, targetBase);
}
std::vector<unsigned char> Liczba::toBaseNumber(const std::vector<unsigned char> &number, const unsigned char oldBase,
                                                const unsigned char newBase) {
    if (number.empty()) return {0};

    std::vector<unsigned char> source = number;
    std::vector<unsigned char> result;

    while (!source.empty()) {
        std::vector<unsigned char> quotient;
        unsigned int remainder = 0;

        for (const unsigned char digit : source) {
            const unsigned int current = remainder * oldBase + digit;
            unsigned char quotientDigit = static_cast<char>(current / newBase);

            remainder = current % newBase;

            if (!quotient.empty() || quotientDigit != 0) quotient.push_back(quotientDigit);
        }
        result.push_back(static_cast<char>(remainder));
        source = quotient;
    }
    std::reverse(result.begin(), result.end());
    return result;
}

void Liczba::wyswietl() const { std::cout << *this; }
void Liczba::print() const { std::cout << *this; }

Liczba Liczba::operator+(const Liczba& other) const {

    int digitA = 0, digitB = 0, digitCarry = 0;
    const std::vector<unsigned char> liczbaA = this->getNumber();
    const std::vector<unsigned char> liczbaB =
        (other.getBase() == this->base) ? other.getNumber() : other.toBaseNumber(this->base);
    std::vector<unsigned char> result;

    const size_t lengthMax = std::max(this->digits.size(), liczbaB.size());
    const size_t lengthLiczba = liczbaA.size();
    const size_t lengthOther = liczbaB.size();

    for (size_t i = 0; i < lengthMax; i++) {
        const int indexA = static_cast<int>(lengthLiczba) - static_cast<int>(i) - 1;
        const int indexB = static_cast<int>(lengthOther) - static_cast<int>(i) - 1;
        digitA = (indexA >= 0) ? liczbaA[indexA] : 0;
        digitB = (indexB >= 0) ? liczbaB[indexB] : 0;
        const int sum = digitA + digitB + digitCarry;
        result.push_back(static_cast<char>(sum % base));
        digitCarry = sum / base;
    }
    if (digitCarry) result.push_back(static_cast<char>(digitCarry));
    std::reverse(result.begin(), result.end());
    return {result, this->getBase()};
}

unsigned char Liczba::charToDigit(unsigned char c) {
    if (c >= '0' && c <= '9') return c - '0';
    c = std::toupper(c);
    return c - 'A' + 10;
}

unsigned char Liczba::digitToChar(const unsigned char d) {
    if (d < 10) return '0' + d;
    return 'A' + d - 10;
}

Liczba Liczba::operator+=(const Liczba& other) { *this = *this + other; return *this; }
Liczba Liczba::operator++() { return *this = *this + 1; };
Liczba Liczba::operator-=(const Liczba& other) { *this = *this - other; return *this; }
Liczba Liczba::operator*=(const Liczba& other) { *this = *this * other; return *this; }
Liczba Liczba::operator/=(const Liczba& other) { *this = *this / other; return *this; }