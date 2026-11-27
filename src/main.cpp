#include "tsp.h"
#include "ga.h"
#include <iostream>
#include <string>
using namespace std;

int main() {
    string files[4] = {"berlin52", "kroA100", "kroA200", "pcb442"};

    // change the loop to i < 4 to test all the files, fow now we will test only the first one
    for (int i = 0; i < 1; i++) {
        TSP tsp;
        bool ok = loadTSP("data/" + files[i] + ".tsp", tsp);
        if (!ok) {
            cout << "Error loading TSP file: " << files[i] << endl;
            return 1;
        }

        // Test tour: 0, 1, 2, ..., n-1
        // vector<int> tour;
        // for (int j = 0; j < tsp.n; j++) {
        //     tour.push_back(j);
        // }

        // cout << files[i] << ": n = " << tsp.n
        //      << ", d(0,1) = " << tsp.dist[0][1]
        //      << ", test tour length = " << tourLength(tour, tsp.dist) << endl;


    //     vector<int> tour;
    //     // Create a tour with all cities in order: 0, 1, 2, ..., n-1
    //     for (int i = 0; i < tsp.n; i++) 
    //     {
    //         tour.push_back(i);
    //     }

    //     mt19937 gen(42);
    //     vector<vector<double>> dist = tsp.dist;   // environment 0

    //     for (int t = 0; t < 10; t++) {
    //         if (t > 0) 
    //         {
    //             dist = makeNextEnvironment(tsp, gen);
    //         }
    //         cout << "Environment " << t
    //             << ": d(0,1) = " << dist[0][1]
    //             << ", d(1,0) = " << dist[1][0]
    //             << ", tour length = " << tourLength(tour, dist) << endl;
    //     }

        mt19937 gaGen(1); // GA seed (different from the DTSP seed 42)
        int popSize = 5;
        vector<Individual> pop = makePopulation(popSize, tsp.n, tsp.dist, gaGen);

            for (int i = 0; i < popSize; i++) {
                cout << "Individual " << i << ": length = " << pop[i].length
                    << ", first cities: ";
                for (int j = 0; j < 5; j++) cout << pop[i].tour[j] << " ";
                cout << endl;
            }


    }  

    return 0;
}