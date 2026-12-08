#ifndef DAY_8_WORD_PASS_PASSW_H
#define DAY_8_WORD_PASS_PASSW_H
#include <string>
#include <vector>

using namespace std;

class Passw {
    int indexStart = 0;
    int indexEnd = 1;
    int shift = 2;

    vector<char> pass;

    int passStart;
    int passLength;

    void step();


public:
    Passw(const string& pass, int passStart, int passLength);

    void process();
    string getPass() const;

};


#endif