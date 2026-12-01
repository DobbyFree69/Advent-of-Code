 #include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <unordered_map>

#include "../../Utils/utils_grid.h"

using namespace std;

unordered_map<int, int> frekvens;

int main() {
    ifstream f("input.txt");

    if (!f) {
        cout << "Problem med fil " << endl;
        return 1;
    }

    vector<int> input;
    string line;


    // Parse input into redTiles
    while (getline(f, line)) {
        if (line.empty())
        {
            continue;
        }
        stringstream ss;
        int rowValue;
        ss << line;
        ss >> rowValue;

        frekvens[rowValue]++;

        input.push_back(rowValue);


    }

    f.close();

    sort(input.begin(), input.end(), [&frekvens] (int x, int y)
    {
        if (frekvens[x]==frekvens[y])
            return x < y;

       // return frekvens[x] > frekvens[y]; //PART 1
        return frekvens[x] < frekvens[y]; // PART 2
    });

    // Move all duplicates to last of vector
    auto it = unique(input.begin(), input.end());

    // Remove all duplicates
    input.erase(it, input.end());


    long long result = (input[0]*input[1]*input[2]);


    printVec(input, " ", "\n");

    cout << " 00000 " << input[0] << endl;
    cout << " 11111 " << input[1] << endl;
    cout << " 22222 " << input[2] << endl;

    cout << "Result " <<  input.size() << " " << result <<  endl;


    return 0;
}