#ifndef DAY_11_SPRAWLING_WAREHOUSE_ACC_H
#define DAY_11_SPRAWLING_WAREHOUSE_ACC_H

#include <vector>
#include <string>
#include <sstream>
#include <algorithm>

using namespace std;

class Acc {
    vector<vector<string>> instructions;
    int startNumber;
    long long result = startNumber;

public:
    Acc(const int start) : startNumber(start) {}

    void processFromStart();
    void processFromEnd();
    void setData(const vector<string>& data);
    long long getResult() const { return result; };
};


#endif
