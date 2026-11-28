#include "tsp.h"
#include <fstream>
#include <iostream>
#include <cmath>
#include <random>
using namespace std;

// Reads the file
bool loadTSP(string filename, TSP& tsp) {
    ifstream file(filename);
    if (!file) {
        cout << "Could not open file " << filename << endl;
        return false;
    }

    // Skip the header until we reach NODE_COORD_SECTION
    string word;
    while (file >> word) {
        if (word == "NODE_COORD_SECTION") break;
    }

    // Read the cities coordinates
    int id;
    double px, py;
    while (file >> id >> px >> py) {
        tsp.x.push_back(px);
        tsp.y.push_back(py);
    }

    // Set the number of cities
    tsp.n = tsp.x.size();

    // Make a table of size n x n
    int n = tsp.n;
    tsp.dist = vector<vector<double>>(n, vector<double>(n, 0.0));

    // Fill it with distances 
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            double dx = tsp.x[i] - tsp.x[j];
            double dy = tsp.y[i] - tsp.y[j];
            double d = sqrt(dx * dx + dy * dy);
            tsp.dist[i][j] = round(d); // round to nearest integer
        }
    }
    return true;
}

// Calculates the total tour distance
double tourLength(const vector<int>& tour, const vector<vector<double>>& dist) {
    int n = tour.size();
    double total = 0;
    for (int i = 0; i < n - 1; i++) {
        total = total + dist[tour[i]][tour[i + 1]]; // distance from city i to city i+1
    }
    total = total + dist[tour[n - 1]][tour[0]];  // back to the first city
    return total;
}


// vector<vector<vector<double>>> makeEnvironments(TSP tsp, int numEnv, int seed) {
//     int n = tsp.n;
//     mt19937 gen(seed);
//     uniform_real_distribution<double> randomNum(0.0, 1.0);

//     vector<vector<vector<double>>> env;

//     // Environment 0 is the original distance table
//     env.push_back(tsp.dist);

//     // Any other environment
//     for (int t = 1; t < numEnv; t++) {
//         vector<vector<double>> table(n, vector<double>(n, 0.0));

//         for (int i = 0; i < n; i++) {
//             for (int j = i + 1; j < n; j++) {
//                 double factor = 0.8 + 0.4 * randomNum(gen); // random factor between 0.8 and 1.2
//                 table[i][j] = factor * tsp.dist[i][j];
//                 table[j][i] = table[i][j];
//             }
//         }
//         env.push_back(table);
//     }
//     return env;
// }


vector<vector<double>> makeNextEnvironment(TSP tsp, mt19937& gen) {
    int n = tsp.n;
    uniform_real_distribution<double> randomNumber(0.0, 1.0); // random number between 0 and 1
    
    // Create a new distance table
    vector<vector<double>> table(n, vector<double>(n, 0.0));

    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            double factor = 0.8 + 0.4 * randomNumber(gen);
            table[i][j] = factor * tsp.dist[i][j];   // new distance
            table[j][i] = table[i][j];               // symmetric distance
        }
    }
    return table;
}