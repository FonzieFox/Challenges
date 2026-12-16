#include "Acc.h"



void Acc::setData(const vector<string>& data) {
    for (const string& s : data) {
        vector<string> instructionLine;
        stringstream ss(s);
        string instruction;
        ss >> instruction >> instruction;
        while (ss >> instruction) {
            instructionLine.push_back(instruction);
        }
        instructions.push_back(instructionLine);
    }
}

void Acc::processFromStart()
{
    for (vector instructionLine : instructions) {
        if (instructionLine.size() == 7)
        {
            switch (instructionLine[5][0]) {
            case '<':
                if (result >= strtoll(instructionLine[6].data(), nullptr, 10))
                    continue;
                break;
            case '>':
                if (result <= strtoll(instructionLine[6].data(), nullptr, 10))
                    continue;
                break;
            default:
                break;
            }
        }

        long long val1;
        char op;
        long long val2;

        if (instructionLine[0][0] == 'a') {
            val1 = result;
            op = instructionLine[1][0];
            val2 = strtoll(instructionLine[2].data(), nullptr, 10);
        } else {
            val1 = strtoll(instructionLine[0].data(), nullptr, 10);
            op = instructionLine[1][0];
            val2 = result;
        }

        if (op == '-') {
            result = val1 - val2;
        } else {
            result = val1 + val2;
        }
    }
}


void Acc::processFromEnd() {
    vector<vector<string>> reversedInstructions = instructions;
    ranges::reverse(reversedInstructions);

    vector<vector<string>> switchedInstructions;
    for (vector instructionLine : reversedInstructions) {
        string val1 = instructionLine[0];
        string op = instructionLine[1];
        string val2 = instructionLine[2];

        if (val2[0] == '-') {
            op = (op[0] == '-') ? "+" : "-";
            val2.erase(0,1);
        }

        if (val2[0] == 'a') {
            if (op[0] == '+') {
                swap(val1, val2);
                op[0] = '-';
            } else {
                val2 = "-" + val2;
                swap(val1, val2);
            }
        } else {
            op = (op[0] == '-') ? "+" : "-";
        }
        vector newInstructionLine = {val1, op, val2};
        if (instructionLine.size() == 7) newInstructionLine.emplace_back("d");
        switchedInstructions.push_back(newInstructionLine);
    }

    vector results = {result};
    for (vector instructionLine : switchedInstructions) {
        vector<long long> resultCopy;


        for (long long & resVal : results)
        {
            if (instructionLine.size() == 4) {
                resultCopy.push_back(resVal);
            }
            long long val1;
            char op;
            long long val2;

            if (instructionLine[0][2] == 'c') {
                val1 = resVal * (instructionLine[0][0] == '-' ? -1 : 1);
                op = instructionLine[1][0];
                val2 = strtoll(instructionLine[2].data(), nullptr, 10);
            } else {
                val1 = strtoll(instructionLine[0].data(), nullptr, 10);
                op = instructionLine[1][0];
                val2 = resVal * (instructionLine[2][0] == '-' ? -1 : 1);;
            }

            if (op == '-') {
                resVal = val1 - val2;
            } else {
                resVal = val1 + val2;
            }
        }

        for (long long & resVal : resultCopy) results.push_back(resVal);
    }

    vector<long long> uniqueResults;
    for (long long & resVal : uniqueResults) {
        if (ranges::find(uniqueResults, resVal) == uniqueResults.end())
            uniqueResults.push_back(resVal);
    }

    result = uniqueResults.size();
}