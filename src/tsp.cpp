#include "tsp.h"
#include <fstream>
#include <iostream>
#include <cmath>
using namespace std;

bool loadTSP(string filename, TSP& tsp) {
    ifstream file(filename);
    if (!file) {
        cout << "Could not open " << filename << endl;
        return false;
    }

    // Skip the header until we reach NODE_COORD_SECTION
    string word;
    while (file >> word) {
        if (word == "NODE_COORD_SECTION") break;
    }

    // Read the cities: each line is  id  x  y
    int id;
    double px, py;
    while (file >> id >> px >> py) {
        tsp.x.push_back(px);
        tsp.y.push_back(py);
    }
    tsp.n = tsp.x.size();

    // Make a table of size n x n
    int n = tsp.n;
    tsp.dist = vector<vector<double>>(n, vector<double>(n));

    // Fill it with distances (rounded to the nearest whole number)
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            double dx = tsp.x[i] - tsp.x[j];
            double dy = tsp.y[i] - tsp.y[j];
            double d = sqrt(dx * dx + dy * dy);
            tsp.dist[i][j] = (int)(d + 0.5);
        }
    }
    return true;
}

double tourLength(vector<int> tour, vector<vector<double>> dist) {
    int n = tour.size();
    double total = 0;
    for (int i = 0; i < n - 1; i++) {
        total = total + dist[tour[i]][tour[i + 1]];
    }
    total = total + dist[tour[n - 1]][tour[0]];  // back to the start
    return total;
}