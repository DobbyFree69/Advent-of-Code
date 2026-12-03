#include <fstream>
#include <iostream>
#include <string>
#include <algorithm>
#include <vector>


#include "../../Utils/utils_grid.h"

#define MAX_ROW 141
#define MAX_COL 141
// #define MAX_ROW 7
// #define MAX_COL 7
using namespace std;

vector<string> lines;
vector<pos> vecPositions;

vector<vector<int>> yXvalues;


void calculateXpositions(vector<string>& inputLines)
{
    yXvalues.clear();
    for (const auto& inputLine : inputLines)
    {
        vector<int> yVectorXValues;
        for (size_t col = 0; col < inputLine.size(); col++)
        {
            if (inputLine[col] == '#')
            {
                yVectorXValues.push_back(static_cast<int>(col));
            }
        }
        yXvalues.push_back(yVectorXValues);
    }
}


int countSquaresPartOne()
{
    int squareCounter = 0;
    unsigned int sizeYXPositions = yXvalues.size();

    for (unsigned int i = 0; i < sizeYXPositions; i++)  //for each row/y-value
    {
        auto sizeXValues = yXvalues[i].size();
        if (sizeXValues < 2) continue;
        for (unsigned int j = 0; j < sizeXValues -1; j++) //get x-values, calculate edge
        {
            for (unsigned int k = j+1; k < sizeXValues; k++)
            {
                int x2 = yXvalues[i][k], x1 = yXvalues[i][j];
                int kantlen = x2-x1;

                int secondYvalue = i+kantlen;
                if (secondYvalue < 0 || secondYvalue >= MAX_ROW) continue;

                if ((lines[secondYvalue][x2] == '#') && (lines[secondYvalue][x1] == '#'))
                    squareCounter++;

     //            //cout << "[dbg] i=" << i << " j=" << j << " k=" << k << " x_j=" << yXvalues[i][j] << " x_k=" << yXvalues[i][k]<< " kantlen=" << kantlen<< " secondY=" << secondYvalue<< " total=" << squareCounter << '\n';
     //            cout << "[chk] (x1,i)=# (x2,i) (x1,secondY)=# (x2,secondY)  (" << x1 << "," << i << ")=" << lines[i][x1]
     // << " (" << x2 << "," << i << ")=" << lines[i][x2]
     // << " (" << x1 << "," << secondYvalue << ")=" << lines[secondYvalue][x1]
     // << " (" << x2 << "," << secondYvalue << ")=" << lines[secondYvalue][x2]
     // << " len=" << kantlen << '\n';
            }
        }
    }

    return squareCounter;
}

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
        // Parse input
        lines.push_back(line);
    }

    f.close();

    calculateXpositions(lines);
    cout << "size of calculatexpositions " << yXvalues.size() << endl;

    cout << " Part ONE " << countSquaresPartOne() << endl;
    //7125
    return 0;
}
