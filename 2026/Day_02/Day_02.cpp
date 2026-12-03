#include <fstream>
#include <iostream>
#include <string>
#include <algorithm>
#include <vector>
#include <map>

using namespace std;

string input;
map<char, int> charIndex;
//rvbgyo
string colors = "roygbv";
//               123456

int countStegNext(char charFrom, char charTo)
{
    int intFrom = charIndex[charFrom];
    int intTo = charIndex[charTo];

    int steg = (intTo - intFrom);
    //cout << "steg innan if " << steg << endl;

    if (steg <= 0)
        steg = (6 + steg);

    return steg;
}

int runRobotProgramPartOne(string inputStr, char startColor)
{
    int counter = 0;
    int programLen = inputStr.length();
    for (auto& colorCurrent : inputStr)
    {
        counter += countStegNext(startColor, colorCurrent);

        startColor = colorCurrent;
        //cout << " counter " << counter << endl;
    }

    return counter;
}

int main() {
    ifstream f("input.txt");
    if (!f) {
        cout << "Problem med fil " << std::endl;
        return 1;
    }

    string line;
    getline(f, input);
        // Parse input
    cout << "input " << input << endl;

    f.close();

    int colorsLen= colors.length();             //Populate map: str char -> index+1
    for (int i = 0; i < colorsLen; i++)
    {

        charIndex[colors[i]] = i+1;
        cout<< colors[i]<< " " << charIndex[colors[i]] << " ";
    }

    cout << "g->g" << countStegNext('g', 'g') << " ";

    cout << "Part 1 " << runRobotProgramPartOne(input, 'r') << endl;


    //PART TWO
    string sortedInput = input;
    charIndex['r'] = 7;
    auto compare = [&](char a, char b) {return charIndex[a] > charIndex[b]; };
    sort(sortedInput.begin(), sortedInput.end(), compare);
    cout << " Sorted string " << sortedInput << endl;



    string lineSorted = "";
    //getline(f2, lineSorted);
    // Parse input
    cout << "LineSorted " << lineSorted << endl;

    charIndex['r'] = 1;

    cout << "Part 2 " << runRobotProgramPartOne(sortedInput, 'r') << endl;
    return 0;
}
