#ifndef ZAD_4_3_KALKULATOR_H
#define ZAD_4_3_KALKULATOR_H

#include <string>
#include <vector>
#include <iostream>
#include <algorithm>

#include "InputValid.h"

static const std::string SEPARATORS = " /:;-_\\()!#$&~\"'=+?><`";
static const enum ERROR_CODE {
    BASE_NOT_PRINTABLe
};

class Liczba {
protected:
    unsigned char base;

private:
    std::vector<unsigned char> digits;

    static std::vector<unsigned char> toBaseNumber(const std::vector<unsigned char> &digits, unsigned char oldBase, unsigned char newBase);
    static std::string toString(const std::vector<unsigned char>& digits);
    static std::vector<unsigned char> toDigits(const std::string& number);
    static unsigned char charToDigit(unsigned char c);
    static unsigned char digitToChar(unsigned char d);
    static unsigned char findBase(const std::vector<unsigned char>& digits);

public:
    Liczba() : Liczba(Input::read<unsigned char>("Podaj podstawe systemu: ")) {};
    Liczba(const unsigned char base) : Liczba(readNumber(base), base) {};
    Liczba(const std::string &number, unsigned char base);
    Liczba(const std::vector<unsigned char> &number, unsigned char base);
    Liczba(const Liczba &other, const unsigned char base) : base(base), digits(other.toBaseNumber(base)) {};
    Liczba(const Liczba &other) : base(other.base), digits(other.digits) {};

    virtual ~Liczba() = default;

    friend std::ostream& operator<<(std::ostream& os, const Liczba& liczba);
    virtual void wyswietl() const;
    virtual void print() const;

    std::vector<unsigned char> getNumber() const;
    virtual unsigned char getBase() const { return base; }

    std::vector<unsigned char> toBaseNumber(unsigned char base) const;
    std::string toString() const;

    static bool isNumberInBase(const std::string& number, unsigned char base);
    static std::string readNumber(unsigned char base);


    Liczba operator+(const Liczba& other) const;
    Liczba operator-(const Liczba& other) const;
    Liczba operator*(const Liczba& other) const;
    Liczba operator/(const Liczba& other) const;

    Liczba operator++();
    Liczba operator+=(const Liczba& other);
    Liczba operator-=(const Liczba& other);
    Liczba operator*=(const Liczba& other);
    Liczba operator/=(const Liczba& other);

};


class LiczbaDwojkowa : public Liczba {
public:
    LiczbaDwojkowa() : Liczba(2) {};
    LiczbaDwojkowa(const Liczba &liczba) : Liczba(liczba, 2) {};
    LiczbaDwojkowa(const std::string &number) : Liczba(number, 2) {};
};

class LiczbaDziesietna : public Liczba {
public:
    LiczbaDziesietna() : Liczba(10) {};
};

class LiczbaSzesnastkowa : public Liczba {
public:
    LiczbaSzesnastkowa() : Liczba(16) {};
};

#endif