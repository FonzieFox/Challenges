#ifndef DAY_4_PERILOUS_PIER_WORD_H
#define DAY_4_PERILOUS_PIER_WORD_H
#include <string>
#include <vector>
#include <iostream>

//#define DEBUG

using namespace std;

class Word {
private:
    std::string word;
    int length;
    int cost = 0;
    int letterCount = 0;
    int emptyCount = 0;

public:
    Word(const string &word);

    int getCost() const { return cost; }
    void setCost(const int cost) { this->cost = cost; };
    int getLength() const { return length; }
    bool costEfficient(int shift) const;
    void concatenate(const string& word) { this->word += word; }

};

class Dictionary {
    vector<Word> words;

public:
    Dictionary() = default;
    Dictionary(const vector<string>& wordTable);

    int getTotalCost() const;
};


#endif