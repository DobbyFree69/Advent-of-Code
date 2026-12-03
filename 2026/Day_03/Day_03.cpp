#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#include "utils_grid.h"

int main() {
    std::ifstream f("input.txt");
    if (!f) {
        std::cout << "Problem med fil " << std::endl;
        return 1;
    }

    std::string line;
    while (std::getline(f, line)) {
        if (line.empty()) {
            continue;
        }
        // Parse input
    }

    f.close();
    return 0;
}
