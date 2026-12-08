#include "Passw.h"


Passw::Passw(const string& pass, const long long passStart, const long long passLength) {
    for (const char passChar : pass) this->passIn.push_back(passChar);
    this->passLength = passLength;
    this->passStart = passStart;
}

string Passw::getPass() const {
    string result;
    for (long long i = 0; i < passLength; i++) {
        result += passOut[i];
    }
    return result;
}

void Passw::process() {
    for (long long i = passStart; i < passStart + passLength; i++) {
        passOut.push_back(getLetter(i));
    }
}

long long Passw::stepBack(const long long index) const {
    const long long step = getStep(index);
    const long long offset = index - getStepStart(step);
    return (2*step) - 2 - offset;
}

char Passw::getLetter(long long index) const {
    while (index >= passIn.size()) {
        index = stepBack(index);
    }
    return passIn[index];
}

long long Passw::getStepStart(const long long step) const {
    return passIn.size() + (step * (step - 1)) / 2;
}

long long Passw::getStep(const long long index) const {
    return (1 + sqrtl(1 + 8.0 * (index - passIn.size()))) / 2;
}
