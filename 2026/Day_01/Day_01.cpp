 #include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <set>


using namespace std;

int main() {
    ifstream f("input.txt");

    if (!f) {
        cout << "Problem med fil " << endl;
        return 1;
    }

    vector<string> Lines;
    set<string> Set;
    string line;


    // Parse input into redTiles
    while (getline(f, line)) {
        if (line.empty())
        {
            continue;
        }
        Lines.push_back(line);
        Set.insert(line);

    }

    f.close();

    cout << "Result " <<  Lines.size() << " " << Set.size() << endl;
    return 0;
}