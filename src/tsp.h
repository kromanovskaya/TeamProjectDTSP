#ifndef TSP_H
#define TSP_H

#include <vector>
#include <string>
#include <random>
using namespace std;

struct TSP {
    // number of cities
    int n;
    // x coordinate of each city
    vector<double> x;
    // y coordinate of each city
    vector<double> y;
    // distance from city i to city j
    vector<vector<double>> dist;
};

// Reads the file 
bool loadTSP(string filename, TSP& tsp);

// Calculates the total tour distance
double tourLength(const vector<int>& tour, const vector<vector<double>>& dist);

// Generates multiple environments for the TSP problem
// vector<vector<vector<double>>> makeEnvironments(TSP tsp, int numEnv, int seed);

// Makes one new distance table from the original one
// gen is the DTSP random generator (seed 42). It is passed by reference (&)
// so that it keeps its state between calls.
// mt19937 is a modern random number generator 
vector<vector<double>> makeNextEnvironment(TSP tsp, mt19937& gen);

#endif