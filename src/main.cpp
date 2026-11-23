#include <iostream>
#include "tsp.h"
using namespace std;

int main() {
    string files[4] = {"berlin52", "kroA100", "kroA200", "pcb442"};

    for (int k = 0; k < 4; k++) {
        TSP tsp;
        bool ok = loadTSP("data/" + files[k] + ".tsp", tsp);
        if (!ok) return 1;

        // Test tour: 0, 1, 2, ..., n-1
        vector<int> tour;
        for (int i = 0; i < tsp.n; i++) {
            tour.push_back(i);
        }

        cout << files[k] << ": n = " << tsp.n
             << ", d(0,1) = " << tsp.dist[0][1]
             << ", test tour length = " << tourLength(tour, tsp.dist) << endl;
    }
    return 0;
}