#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>

#include "Microwave.h"

constexpr bool TEST = false;

using namespace std;

long processBtns(const string& filename);


int main() {
    const string filename = "Input.txt";

    long result;

    if (TEST) {
        int testNr = 1;
        while (true) {
            string testFilename = "t";
            testFilename += to_string(testNr);
            testFilename += filename;
            result = processBtns(testFilename);
            if (result == -1) break;

            cout << "test " << testNr << ": " << result << endl;

            testNr++;
        }
    } else {
        result = processBtns(filename);

        cout << "result: " << result << endl;
    }


    return 0;
}

long processBtns(const string& filename) {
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
        data.push_back(word.substr(1, word.length()-2));
    }

#ifdef DEBUG
    cout << "> loaded file" << endl;
#endif

    ////
    int result = 0;
    vector<int> results;
    results.push_back(0);
    while (true) {
        bool anyChange = false;
        int found = 0;
        for (string& btn : data) {
            vector<int> temp;
            for (int number : results) {
                int returned = Microwave::processBtn(number, btn);
                temp.push_back(returned);
            }
            for (int t : temp) {
                if (find(results.begin(), results.end(), t) == results.end()) {
                    results.push_back(t);
                    found++;
                    anyChange = true;
                }
            }
        }
        cout << "found: " << found << " | current numbers: " << results.size() << endl;
        if (!anyChange) break;
    }

    for (const int i : results) {
        result += i;
    }

#ifdef DEBUG
    cout << "> done" << endl;
#endif

    fin.close();
    return result;
}
