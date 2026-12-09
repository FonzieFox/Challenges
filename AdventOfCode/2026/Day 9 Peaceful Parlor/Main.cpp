#include <cstring>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#include "Grid.h"


#define RESULT_TYPE long long
#define ERROR (-1)
constexpr bool TEST = false;

using namespace std;

RESULT_TYPE process(const string& filename);


int main() {
    const string filename = "Input.txt";

    RESULT_TYPE result;

    if (TEST) {
        int testNr = 1;
        while (true) {
            string testFilename = "t";
            testFilename += to_string(testNr);
            testFilename += filename;
            result = process(testFilename);
            if (result == ERROR) break;

            cout << "test " << testNr << ": " << result << endl;

            testNr++;
        }
    } else {
        result = process(filename);

        cout << "result: " << result << endl;
    }


    return 0;
}

RESULT_TYPE process(const string& filename) {

    ifstream fin(filename);
    if (!fin) return ERROR;

#ifdef DEBUG
    cout << "> working on file: " << filename << endl;
#endif

    Grid grid;
    string line;
    vector<vector<Cell*>> data;
    while (getline(fin, line)) {
        data.emplace_back();
        for (const char c : line) {
            data.back().emplace_back(grid.getCellRef(c));
        }
    }

    grid.setData(data);

#ifdef DEBUG
    cout << "> loaded file" << endl;
#endif

    ////

    grid.process();

    RESULT_TYPE result = grid.getCost();

#ifdef DEBUG
    cout << "> done" << endl;
#endif

    fin.close();
    return result;
}

