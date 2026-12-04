#include "word.h"

#include <cmath>


Dictionary::Dictionary(const vector<string>& wordTable) {
    string wordsJoin;
    for (const string& word : wordTable) {
        wordsJoin += word;
    }
    const Word newWord(wordsJoin);
    words.push_back(newWord);
}

int Dictionary::getTotalCost() const {
    int totalCost = 0;
    for (const Word& word : words)
        totalCost += word.getCost();
    return totalCost;
}

Word::Word(const string &word) {
    this->word = word;
    length = word.length();
    cost = word.length();

    for (int i = 0; i < length; i++) {
        if (word[i] == '?') emptyCount++;
        else letterCount++;
    }

    for (int i = 1; i < length; i++) {
        if (costEfficient(i)) {
#ifdef DEBUG
            cout << "word: \t" << word << "\t| cost: " << static_cast<int>(i) << endl;
#endif
            cost = i;
            break;
        }
    }
}

bool Word::costEfficient(const int shift) const {
    const int rows = ceil(length / static_cast<float>(shift));
    vector<string> parts(rows);
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < shift; c++) {
            if (const int index = (r*shift)+c; index >= length) parts[r] += '?';
            else parts[r] += word[index];
        }
    }

    for (int c = 0; c < shift; c++) {
        bool isTaken = false;
        char letter;
        for (int r = 0; r < rows; r++) {
            if (parts[r][c] != '?') {
                if (isTaken && letter != parts[r][c]) return false;
                letter = parts[r][c];
                isTaken = true;
            }
        }
    }
    return true;
}