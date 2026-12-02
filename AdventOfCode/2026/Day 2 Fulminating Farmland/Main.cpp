#include <iostream>
#include <fstream>


using namespace std;


string getColors(const string& filename, const string &COLORS) {
    string OUTPUT;
    unsigned char colorIndex = 0;

    string NEW_COLORS;
    NEW_COLORS += COLORS[0];
    for (int i = 0; i< COLORS.length()-1; i++) {
        NEW_COLORS += COLORS[COLORS.length() - i -1];
    }

    ifstream file;
    file.open(filename, ios::in);

    if(!file) {
        return "";
    }

    while (true) {
        while (true) {
            int letter = file.get();
            if (file.eof()) break;
            if (letter == NEW_COLORS[colorIndex]) OUTPUT += letter;
        }
        file.clear();
        file.seekg(0);

        colorIndex++;
        if (colorIndex >= NEW_COLORS.length()) break;
    }

    file.close();

    return OUTPUT;
}


int main() {
    const string COLORS = "roygbv";
    unsigned char COLOR_INDEX = 0;
    const string filename = "Input.txt";
    unsigned long inputIndex = 0;

    unsigned long travel = 0;



    const string SEEK_COLOR = getColors(filename, COLORS);

    while (true) {
        if (inputIndex == SEEK_COLOR.length()) break;

        while (true) {
            travel++;
            COLOR_INDEX++;
            if (COLOR_INDEX >= COLORS.length()) COLOR_INDEX = 0;
            if (SEEK_COLOR[inputIndex] == COLORS[COLOR_INDEX]) break;
        }
        inputIndex++;
    }

    cout << travel << '\n';


    return 0;
}