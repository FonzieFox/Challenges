#include <iostream>
#include <fstream>
#include <vector>
#include <string>

#include "Microwave.h"
#include "Kalkulator.h";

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
    Liczba input(0, static_cast<unsigned char>(data.size()));

    bool results[UINT_MAX];
    for (int i = 0; i < UINT_MAX; i++) results[i] = false;

    for (unsigned int i = 6; i < UINT_MAX; i++) {
        vector<string> dataRow;
        input[0]++;
        for (int j = 0; j < input.size(); j++)
            if (input[j] >= data.size()) {
                if (j+1 < input.size()) {
                    input.push_back(0);
                    input[j]=0;
                } else {
                    input[j]++;
                }
            }

        const Microwave btns({dataRow});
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
