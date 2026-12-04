#include <iostream>
#include <fstream>
#include <vector>
#include <string>

#include "word.h"

constexpr bool TEST = false;

using namespace std;

long process(const string& filename);


int main() {
    const string filename = "Input.txt";

    long result;

    if (TEST) {
        int testNr = 1;
        while (true) {
            string testFilename = "t";
            testFilename += to_string(testNr);
            ifstream fin(testFilename + filename);

            result = process(testFilename + filename);
            if (result == -1) break;

            fin.close();

            cout << "test " << testNr << ": " << result << endl;

            testNr++;
        }
    } else {
        result = process(filename);

        cout << "result: " << result << endl;
    }


    return 0;
}

long process(const string& filename) {
    int rows = 0;

    ifstream fin(filename);
    if (!fin) return -1;

    string word;
    while (getline(fin, word)) rows++;
    fin.clear();
    fin.seekg (0, ios::beg);

#ifdef DEBUG
    cout << "> words: " << rows << endl;
#endif

    vector<string> data;
    data.resize(rows);
    for (int cRow = 0; cRow < rows; cRow++) {
        fin >> data[cRow];

    }

#ifdef DEBUG
    cout << "> loaded file" << endl;
#endif

    ////
    const Dictionary dict(data);

#ifdef DEBUG
    cout << "> done" << endl;
#endif

    fin.close();
    return dict.getTotalCost();
}
