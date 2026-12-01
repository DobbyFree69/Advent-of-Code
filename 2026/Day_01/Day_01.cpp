 #include <fstream>
#include <iostream>
#include <string>
#include <vector>

#include "Utils/utils_grid.h"

using namespace std;

int main() {
    ifstream f("input.txt");

    if (!f) {
        cout << "Problem med fil " << endl;
        return 1;
    }
    vector<string> Lines;
    string line;
    // Parse input into redTiles
    while (getline(f, line)) {
        if (line.empty()) {
            continue;
        }
        
       Lines.push_back(line);
    }

    f.close();

    cout << "Result " <<  << " " << endl;
    return 0;
}