#include <cstring>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#include "Grid.h"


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
            testFilename += filename;
            result = process(testFilename);
            if (result == -1) break;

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
    int result;

    ifstream fin(filename);
    if (!fin) return -1;

#ifdef DEBUG
    cout << "> words: " << rows << endl;
#endif

    string line;
    vector<Cell> data;
    while (fin >> line) {
        Cell cell;
        cell.pushValue(strtol(strtok(line.data(), "-"), nullptr, 10));
        while (const int value = strtol(strtok(nullptr, ","), nullptr, 10))
            cell.pushValue(value);
        data.push_back(cell);
    }

#ifdef DEBUG
    cout << "> loaded file" << endl;
#endif

    ////
    Grid grid(data);

    grid.fixConnections();
    grid.createGrid();
    grid.rotate();

        result = 0;
     vector<int> coord = grid.findID(2026);
     //result = grid.getValue(12, 20);
     cout << coord[0] << "," << coord[1] << " result: " << result << endl;

    coord = grid.findID(2);
    //result = grid.getValue(12, 21);
    cout << coord[0] << "," << coord[1] << " result: " << result << endl;

    coord = grid.findID(3);
    //result = grid.getValue(12, 22);
    cout << coord[0] << "," << coord[1] << " result: " << result << endl;

    // grid.rotate();
    //
    // coord = grid.findID(7);
    // result = grid.getValue(11, 20);
    // cout << coord[0] << "," << coord[1] << " result: " << result << endl;
    //
    // grid.rotate();
    //
    // coord = grid.findID(7);
    // result = grid.getValue(11, 20);
    // cout << coord[0] << "," << coord[1] << " result: " << result << endl;



#ifdef DEBUG
    cout << "> done" << endl;
#endif

    fin.close();
    return result;
}

