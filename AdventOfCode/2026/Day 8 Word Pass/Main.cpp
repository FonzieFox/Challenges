#include <cstring>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#include "Passw.h"


#define RESULT_TYPE string
#define ERROR "-1"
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

    string line;

    getline(fin, line);
    strtok(line.data(), " ");
    const string seed = strtok(nullptr, " ");

    getline(fin, line);
    strtok(line.data(), ":");
    const long long passStart = strtol(strtok(nullptr, " "), nullptr, 10);

    getline(fin, line);
    strtok(line.data(), ":");
    const long long passLen = strtol(strtok(nullptr, " "), nullptr, 10);

    //Passw data(seed , passStart-1, passLen);
    Passw data(seed , passStart-1+100000000000000, passLen);

#ifdef DEBUG
    cout << "> loaded file" << endl;
#endif

    ////

    data.process();

    RESULT_TYPE result = data.getPass();

#ifdef DEBUG
    cout << "> done" << endl;
#endif

    fin.close();
    return result;
}

