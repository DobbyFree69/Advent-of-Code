#include <fstream>
#include <iostream>
#include <string>
#include <ranges>
#include <vector>

#include "../../Utils/utils_grid.h"

using namespace std;

vector<string> lines;



vector<int> buttons = {0, 1, 2, 3, 4, 5, 6, 7, 8};

int allButtonCombinations(vector<int>& buttonsVec)
{

}

string pressButtonCombination(vector<int>& buttonCombo, string& currentDisplay)
{

    for (auto& button : buttonCombo)
    {
        switch (button)
        {
        case 0:         //[4] Append A to displayed value
            //case 0;
        case 1:         //[*7] Multiplies the displayed value by A

        case 2:        //[/3] When pressed, divides the displayed value by A, rounded down.

        case 3:         //[0->3] When pressed, replaces all instances of A in the displayed value with B.

        case 4:         //[oct] When pressed, replaces the displayed value with the digits of its octal representation.

        case 5:         //[bksp] When pressed, removes the rightmost digit of the displayed value.

        case 6:         //[*6] Multiplies the displayed value by B

        case 7:         //[9] Append B to displayed value

        case 8:         //[1->9] When pressed, replaces all instances of C in the displayed value with D.

        default:
        }
    }
}

int main() {



    cout << "Size lines " << lines.size() << endl;
    return 0;
}
