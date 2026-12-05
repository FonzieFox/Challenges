#ifndef DAY_5_RHYTHMIC_FACTORY_MICROWAVE_H
#define DAY_5_RHYTHMIC_FACTORY_MICROWAVE_H

#include <string>
#include <vector>
#include <iostream>
#include <format>
#include <sstream>

using namespace std;



class Microwave {
private:
    std::pmr::vector<string> btns;
    int number;

public:
    Microwave() = default;
    Microwave(const vector<string>& btns);

    void process();
    static int processBtn(int number, const string& btn);
    static int bcksp(int number);
    static int replace(int number, int from, int to);

    int getNumber() const { return number; }


};


#endif
