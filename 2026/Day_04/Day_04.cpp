#include <fstream>
#include <iostream>
#include <string>
#include <unordered_set>
#include <vector>

#include "../../Utils/utils_grid.h"

using namespace std;

vector<string> lines;

string deduplicate(const string& s)
{
    unordered_set<char> seen;
    string result;

    for (char c : s)
    {
        if (c == '?')
            continue;
        if (seen.insert(c).second)
            result.push_back(c);
    }
    return result;
}

int findFewestInstructionForBarcode(string& line)
{
    string dedupLine = deduplicate(line);
    auto dedupLineLen = dedupLine.length();
    auto lineLen = line.length();

    int instrLen = max<int>(1, dedupLineLen);
    for (; instrLen <= lineLen; instrLen++)
    {
        string subStr(instrLen, '?');

        bool matches = true;

        for (int j = 0; j < lineLen; j++)
        {
            if (line[j] == '?')
                continue;

            if (subStr[j%instrLen] == '?')
            {
                subStr[j%instrLen] = line[j];
            }
            else if (subStr[j%instrLen] != line[j])
            {
                matches = false;
                break;
            }
        }
        if (matches)
            return subStr.length();
    }
}

int solvePartTwo(vector<string>& input)
{
    string bigChompky = "";

    for (auto& str : input)
        bigChompky.append(str);

    return findFewestInstructionForBarcode(bigChompky);
}

int solvePartOne(vector<string>& input)
{
    int accumulatedLengths = 0;

    for (auto line:input)
        accumulatedLengths += findFewestInstructionForBarcode(line);

    return accumulatedLengths;
}

int main() {
    ifstream f("input.txt");
    if (!f) {
        cout << "Problem med fil " << endl;
        return 1;
    }

    string line;
    while (getline(f, line))
    {
        if (line.empty())
            continue;
        lines.push_back(line);
    }

    f.close();

    cout << "Size lines " << lines.size() << endl;
    int partOne= solvePartOne(lines);
    cout << "Part One " <<  partOne << endl ;
    int partTwo = solvePartTwo(lines);
    cout << "Part TWO " <<  partTwo << endl ;
    return 0;
}
