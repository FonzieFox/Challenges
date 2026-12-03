#include <iostream>
#include <fstream>
#include <vector>

#include "square.h"

using namespace std;

long process(const string& filename);



int main() {
    const string filename = "Input.txt";

    long result;

    if (constexpr bool TEST = false) {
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


        cout << result << endl;
    }


    return 0;
}

long process(const string& filename) {
    int rows = 0, cols = 2;
    long result;

    ifstream fin(filename);
    if (!fin) return -1;

    int letter;
    while (true) {
        letter = fin.get();
        if (letter == '\n') break;
        rows++;
    }
    while (true) {
        letter = fin.get();
        if (letter == '\n') cols++;
        if (fin.eof()) break;
    }
    fin.clear();
    fin.seekg (0, ios::beg);

    std::vector<std::vector<char>> data(cols, std::vector<char>(rows));
    for (int cRow = 0; cRow < rows; cRow++) {
        for (int cCol = 0; cCol < cols; cCol++) {
            fin >> data[cCol][cRow];
        }
    }
    const Plane plane(data, rows, cols);


    fin.close();
    return plane.getSquares();
}