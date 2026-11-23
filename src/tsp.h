#ifndef TSP_H
#define TSP_H

#include <vector>
#include <string>
using namespace std;

struct TSP {
    int n;                        // number of cities
    vector<double> x;             // x coordinate of each city
    vector<double> y;             // y coordinate of each city
    vector<vector<double>> dist;  // distance table: dist[i][j]
};

// Reads the file and fills the TSP struct. Returns false if the file can't open.
bool loadTSP(string filename, TSP& tsp);

// Length of a tour, including the trip back to the first city.
double tourLength(vector<int> tour, vector<vector<double>> dist);

#endif