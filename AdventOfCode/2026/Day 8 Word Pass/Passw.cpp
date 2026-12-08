#include "Passw.h"


Passw::Passw(const string& pass, const int passStart, const int passLength) {
    for (const char passChar : pass) this->pass.push_back(passChar);
    this->passLength = passLength;
    this->passStart = passStart;
}

string Passw::getPass() const {
    string result;
    for (int i = passStart; i < passStart + passLength; i++) {
        result += pass[i];
    }
    return result;
}

void Passw::process() {
    while (pass.size() < passStart + passLength) step();
}

void Passw::step() {
    for (int i = indexEnd-1; i >= indexStart; i--)
        pass.push_back(pass[i]);
    indexStart++;
    indexEnd += 2;
    shift++;
}