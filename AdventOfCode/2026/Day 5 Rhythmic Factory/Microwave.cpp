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
    for (const auto & btn : btns)
        processBtn(number, btn);
}

int Microwave::processBtn(int number,const string& btn) {
    stringstream vout;

    const int oldNumber = number;
    switch (btn[0]) {
        case 'b':
            number = bcksp(number);
            break;
        case 'o':
            vout << oct << number;
            number = stoi(vout.str());
            vout.clear();
            vout.flush();
            vout.seekp(0);
            break;
        case '*':
            number *= stoi(btn.substr(1, btn.length()-1));
            break;
        case '/':
            number /= stoi(btn.substr(1, btn.length()-1));
            break;
        default:
            if (btn[1] == '-') {
                number = replace(number, btn[0], btn[3]);
            } else {
                number *= 10;
                number += stoi(btn);
            }
    }
    if (to_string(number).length() > 4) number = oldNumber;
    return number;
}

int Microwave::bcksp(const int number) {
    return number/10;
}

int Microwave::replace(int number, const int from, const int to) {
    const char a = static_cast<char>(from);
    const char b = static_cast<char>(to);
    string strNumber = to_string(number);
    for (unsigned int i = 0; i < strNumber.length(); i++)
        if (strNumber[i] == a)
            strNumber[i] = b;
    number = stoi(strNumber);
    return number;
}