#include <iostream>
#include <fstream>
#include <vector>

using namespace std;

int main() {

    vector<int> count;
    count.resize(1000);

    fstream file("ID.txt", ios::in);

    while (!file.eof()) {
        int number;
        file >> number;
        if (file.eof()) {
            break;
        }
        count[number]++;
    }

    vector<int> maxIndex, maxCount;
    vector<int> minIndex, minCount;
    maxIndex.resize(3);
    maxCount.resize(3);
    minIndex.resize(3);
    minCount.resize(3);
    for (int i = 0; i < 3; i++) {
        maxCount[i] = 0;
        maxIndex[i] = 0;
        minCount[i] = 999999;
        minIndex[i] = 999999;
        for (int j = 0; j < count.size(); j++) {
            if (count[j] > maxCount[i]) {
                maxCount[i] = count[j];
                maxIndex[i] = j;
            }
            if (count[j] < minCount[i] && count[j] != 0) {
                minCount[i] = count[j];
                minIndex[i] = j;
            }
        }
        count[maxIndex[i]] = 0;
        count[minIndex[i]] = 0;
    }

    file.close();

    cout << maxIndex[0] * maxIndex[1] * maxIndex[2] << endl;
    cout << minIndex[0] * minIndex[1] * minIndex[2] << endl;


    return 0;
}