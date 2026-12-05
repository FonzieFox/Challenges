#include "Microwave.h"

Microwave::Microwave(const vector<string>& btns) {
    number = 0;
    for (unsigned int i = 0; i < btns.size(); i++)
        if (btns[i] != "") number++;
    this->btns.resize(number);
    for (unsigned int i = 0; i < number; i++) {
        if (btns[i].length() > 2) this->btns[i] = btns[i].substr(1, btns[i].length()-2);
    }

    number = 0;

    process();
}

void Microwave::process() {
    stringstream vout;
    for (unsigned int i = 0; i < btns.size(); i++) {
        int oldNumber = number;
        switch (btns[i][0]) {
        case 'b':
            bcksp();
            break;
        case 'o':
            vout << oct << number;
            number = stoi(vout.str());
            vout.clear();
            vout.flush();
            vout.seekp(0);
            break;
        case '*':
            number *= stoi(btns[i].substr(1, btns[i].length()-1));
            break;
        case '/':
            number /= stoi(btns[i].substr(1, btns[i].length()-1));
            break;
        default:
            if (btns[i][1] == '-') {
                replace(btns[i][0], btns[i][3]);
            } else {
                number *= 10;
                number += stoi(btns[i]);
            }
        }
        if (to_string(number).length() > 4) number = oldNumber;
    }
}

void Microwave::bcksp() {
    number/=10;
}
void Microwave::replace(const int from, const int to) {
    const char a = static_cast<char>(from);
    const char b = static_cast<char>(to);
    string strNumber = to_string(number);
    for (unsigned int i = 0; i < strNumber.length(); i++)
        if (strNumber[i] == a)
            strNumber[i] = b;
    number = stoi(strNumber);
}