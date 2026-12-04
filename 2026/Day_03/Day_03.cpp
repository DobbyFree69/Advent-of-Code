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
vector<pos> vecPositions;       //store positions of all trees #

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
                yVectorXValues.push_back(static_cast<int>(col));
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
            }
        }
    }

    return squareCounter;
}

bool isEarlierPos(const pos& a, const pos& b)
{
    if (a.y != b.y)
        return a.y < b.y;
    return a.x < b.x;
}

 int countSquaresPartTwo(vector<pos>& vPos, Grid& gridvar)
{
    int counterSquares = 0;
    auto sizeVpos = vPos.size();
    for (unsigned int i = 0; i < sizeVpos; i++)                    //check for each position/tree
    {
        for (unsigned int j = i+1; j< sizeVpos; j++)              //if there is another tree/position that might be a square
        {
            pos t1 = vPos[i];
            pos t2 = vPos[j];

            pos diff = t2.diffPos(t1);                  //diff: t2-t1
            pos rotation{diff.y, -diff.x};

            pos t3 = t1.addPos(rotation);
            pos t4 = t2.addPos(rotation);

            bool in3 = gridvar.isInRange(t3);
            bool in4 = gridvar.isInRange(t4);

            if (!gridvar.isInRange(t3)  || !gridvar.isInRange(t4) )
                continue;
            if (!isEarlierPos(t1, t3) || !isEarlierPos(t1, t4))
                continue;       //Make sure it is the top-left corner

            char charAtT3 = gridvar.at(t3);
            char charAtT4 = gridvar.at(t4);

            if (charAtT3 == '#' && charAtT4 == '#')
                counterSquares++;
        }
    }
    return counterSquares;
}

int main() {
    ifstream f("input.txt");
    if (!f) {
        cout << "Problem med fil " << endl;
        return 1;
    }

    string line;
    while (getline(f, line)) {
        if (line.empty())
            continue;
        // Parse input
        lines.push_back(line);
    }

    f.close();

    calculateXpositions(lines);

    cout << " Part ONE " << countSquaresPartOne() << endl;

    Grid gridInput(lines);
    gridInput.printRange();
    vecPositions = gridInput.findAllChPos('#');         //Populate vecPositions

    sort(vecPositions.begin(), vecPositions.end());
    //countSquaresPartTwo(vecPositions, gridInput);

    cout << " Part TWO " << countSquaresPartTwo(vecPositions, gridInput) << endl;


    //7125
    return 0;
}
