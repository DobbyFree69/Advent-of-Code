#include <fstream>
#include <iostream>
#include <string>
#include <ranges>
#include <vector>

#include "../../Utils/utils_grid.h"

using namespace std;

vector<string> lines;

int main() {
    ifstream f("input.txt");
    if (!f) {
        cout << "Problem med fil " << endl;
        return 1;
    }

    string line;
    while (getline(f, line)) {
        if (line.empty()) {
            continue;
        }

        lines.push_back(line);
        // Parse input
    }

    f.close();

    cout << "Size lines " << lines.size() << endl;
    return 0;
}
