#ifndef DAY_8_WORD_PASS_PASSW_H
#define DAY_8_WORD_PASS_PASSW_H

#include <string>
#include <vector>
#include <deque>
#include <cmath>

using namespace std;

class Passw {
    deque<char> passIn;
    vector<char> passOut;

    long long passStart;
    long long passLength;

    long long stepBack(long long index) const;
    char getLetter(long long index) const;
    long long getStepStart(long long step) const;
    long long getStep(long long index) const;

public:
    Passw(const string& pass, long long passStart, long long passLength);

    void process();
    string getPass() const;

};


#endif