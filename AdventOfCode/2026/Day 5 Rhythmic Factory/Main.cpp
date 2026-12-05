#include <iostream>
#include <fstream>
#include <vector>
#include <string>

#include "Microwave.h"

constexpr bool TEST = true;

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
    while (fin >> word) {
        data.push_back(word);
    }

#ifdef DEBUG
    cout << "> loaded file" << endl;
#endif

    ////
    int result = 0;
    vector<vector<string>> input;
    for (int i = 6; i < data.size(); i++) {
        vector<string> inRow;
        inRow.push_back(data[i]);
        input.push_back(inRow);
        for (int j = 0; j < data.size(); j++) {
            inRow.clear();
            inRow.push_back(data[i]);
            inRow.push_back(data[j]);
            input.push_back(inRow);
            for (int k = 0; k < data.size(); k++) {
                inRow.clear();
                inRow.push_back(data[i]);
                inRow.push_back(data[j]);
                inRow.push_back(data[k]);
                input.push_back(inRow);
            }
        }
    }
    bool results[9999];
    for (int i = 0; i < 9999; i++) results[i] = false;
    for (vector<string>& dataRow : input) {
        const Microwave btns(dataRow);
        if (btns.getNumber() != 0) {
            cout << btns.getNumber() << ": ";
            for (string& btn : dataRow) {
                cout << btn;
            }
            cout << endl;
            results[btns.getNumber()] = true;
        }
    }

    for (int i = 0; i < 9999; i++) {
        if (results[i] == true) result += i;
    }

#ifdef DEBUG
    cout << "> done" << endl;
#endif

    fin.close();
    return result;
}
