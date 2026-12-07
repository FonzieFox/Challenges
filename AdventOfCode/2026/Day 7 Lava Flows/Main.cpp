#include <cstring>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#include "Coords.h"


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
    Coords data("SHOVEL"); //found by input analysis
    while (getline(fin, line)) {
        string id = strtok(line.data(), " ");
        strtok(nullptr, " ");
        string type = strtok(nullptr, " ");
        if (type == "at") {
            int x = strtol(strtok(nullptr, ","), nullptr, 10);
            int y = strtol(strtok(nullptr, " "), nullptr, 10);
            data.addKnown(id, x, y);
        } else if (type == "between") {
            string id1 = strtok(nullptr, " ");
            strtok(nullptr, " ");
            string id2 = strtok(nullptr, " ");
            data.addMiddle(id, id1, id2);
        } else {
            strtok(nullptr, " ");
            string realtiveId = strtok(nullptr, " ");
            int x = strtol(strtok(type.data(), ","), nullptr, 10);
            int y = strtol(strtok(nullptr, ","), nullptr, 10);
            data.addRelative(id, x, y, realtiveId);
        }
    }

#ifdef DEBUG
    cout << "> loaded file" << endl;
#endif

    ////
    RESULT_TYPE result;

    data.removeDuplicates();

    auto [x, y] = data.getCoords(data.getSearchedId());
    result = to_string(x)+","+to_string(y);

#ifdef DEBUG
    cout << "> done" << endl;
#endif

    fin.close();
    return result;
}

