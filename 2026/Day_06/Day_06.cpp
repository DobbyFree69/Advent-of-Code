#include <fstream>
#include <iostream>
#include <string>
#include <algorithm>
#include <ranges>
#include <sstream>
#include <vector>
#include <map>
#include <set>

#include "../../Utils/utils_grid.h"

#define MAX_SIZE 41

using namespace std;

vector<string> lines;
map<int, vector<int>> mapConnections;
set<int> visited;
set<int> visitedNodes;

vector<vector<int>> nextLayer;
vector<vector<int>> layers;

struct Con {
    int u;
    int v;

    Con(int a, int b)
    {
        if (a > b) swap(a, b);
        u = a;
        v = b;
    }

    bool operator<(const Con& other) const
    {
        if (u != other.u) return u < other.u;
        return v < other.v;
    }
};

set<Con> setConnections;
vector<Con> vecConnections;
map<size_t, vector<int>> lightsByConnectedLights;       //Maps how many other lights are connected to those lights -> find corners and edges
vector<vector<int>> vecLayers;

void readInput(string filename)
{
    ifstream f(filename);
    if (!f) {
        cout << "Problem med fil " << endl;
        return;
    }

    string line;

    while (getline(f, line)) {
        if (line.empty()) continue; // Skip any blank lines

        size_t dashPos = line.find('-');
        if (dashPos == string::npos) continue; // Ensure '-' exists

        // 1. Extract the source node before the '-'
        int source = stoi(line.substr(0, dashPos));

        // 2. Create a stringstream for everything after the '-'
        stringstream ss(line.substr(dashPos + 1));
        string token;

        // 3. Split by ',' and convert each piece to an integer
        while (getline(ss, token, ',')) {
            if (!token.empty())
            {
                int iToken = stoi(token);
                Con connection(source, iToken);
                if (setConnections.insert(connection).second)
                {
                    mapConnections[source].push_back(iToken);
                    mapConnections[iToken].push_back(source);
                }
            }
        }
    }
    cout << "size map " << mapConnections.size() << endl;
}


void getLayersRec(set<int>& currentLayer, set<int>& visitedNodes)
{
    set<int> nextLayer;
    vector<int> vNextLayer;

    for (auto& currentNode : currentLayer)
    {
        for (int candLight: mapConnections[currentNode])
        {
            if ((visitedNodes.count(candLight) == 0))
            {
                visitedNodes.insert(candLight);
                nextLayer.insert(candLight);
                vNextLayer.push_back(candLight);
            }
        }
    }

    if (nextLayer.empty())
        return;

    visitedNodes.insert(nextLayer.begin(), nextLayer.end());
    layers.push_back(vector<int>(nextLayer.begin(), nextLayer.end()));
    vecLayers.push_back(vNextLayer);

    getLayersRec(nextLayer, visitedNodes);
    return;
}

int main()
{
    readInput("input.txt");

    for (auto& [light, connectedLights] : mapConnections)
    {
        lightsByConnectedLights[connectedLights.size()].push_back(light);
    }
    vector<int> corners = lightsByConnectedLights[2];
    vector<int> outerEdges = lightsByConnectedLights[3];
    vector<int> innerNodes = lightsByConnectedLights[4];

    // Now look up all nodes connected to exactly 2 other nodes:
    for (int light : lightsByConnectedLights[2])
        cout << light << " ";
    cout << "\n outer edges: " << outerEdges.size() << "\n";
    for (auto outerEdge: outerEdges)
    {
        cout << outerEdge << " -> ";
        printVec(mapConnections[outerEdge], " ");
            cout << " \n";
    }

    set<int> setCorners(corners.begin(), corners.end());
    set<int> setOuterEdges(outerEdges.begin(), outerEdges.end());
    set<int> setInnerEdges(innerNodes.begin(), innerNodes.end());

    set<int> setOuterLayer0 = setCorners;
    setOuterLayer0.insert(setOuterEdges.begin(), setOuterEdges.end());
    visitedNodes.insert(setOuterLayer0.begin(), setOuterLayer0.end());

    layers.push_back(vector<int>(setOuterLayer0.begin(), setOuterLayer0.end()));
    vecLayers.push_back(vector<int>(setOuterLayer0.begin(), setOuterLayer0.end()));
    getLayersRec(setOuterLayer0, visitedNodes);

    //Print Layers
    for (size_t i = 0; i < layers.size(); ++i)
    {
        cout << "\nLayer " << i << " (" << layers[i].size() << "): ";
        printVec(layers[i], " ");
        cout << "\n";

        printVec(vecLayers[i], " ");
    }

    cout << "connected to 2026 " << endl;
    printVec(mapConnections[2026]);

    cout << "\n Size sConnections " << setConnections.size() << " vecConnections " << vecConnections.size() << endl;
    return 0;
}
