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

        // mt19937 gaGen(1); // GA seed (different from the DTSP seed 42)
        // int popSize = 5;
        // vector<Individual> pop = makePopulation(popSize, tsp.n, tsp.dist, gaGen);

        //     for (int i = 0; i < popSize; i++) {
        //         cout << "Individual " << i << ": length = " << pop[i].length
        //             << ", first cities: ";
        //         for (int j = 0; j < 5; j++) cout << pop[i].tour[j] << " ";
        //         cout << endl;
        //     }


        // mt19937 gaGen(1);
        // int popSize = 100;
        // vector<Individual> pop = makePopulation(popSize, tsp.n, tsp.dist, gaGen);

        // // Find the average length and the best length of the whole population
        // double sum = 0;
        // double best = pop[0].length;
        // for (int i = 0; i < popSize; i++) {
        //     sum = sum + pop[i].length;
        //     if (pop[i].length < best) 
        //     {
        //         best = pop[i].length;
        //     }
        // }
        // cout << "Population average = " << sum / popSize << ", best = " << best << endl;

        // // Try three values of p and run 1000 tournaments for each
        // double pValues[3] = {1.0, 0.9, 0.5};

        // for (int a = 0; a < 3; a++) {
        //     double winnerSum = 0;
        //     for (int i = 0; i < 1000; i++) {
        //         Individual winner = tournamentSelect(pop, 3, pValues[a], gaGen);
        //         winnerSum = winnerSum + winner.length;
        //     }
        //     cout << "p = " << pValues[a]
        //         << ": average length of winners = " << winnerSum / 1000 << endl;
        // }  


        // mt19937 gaGen(1);
        // int popSize = 100;
        // vector<Individual> pop = makePopulation(popSize, tsp.n, tsp.dist, gaGen);

        // int validCount = 0;
        // for (int i = 0; i < 1000; i++) {
        //     Individual p1 = tournamentSelect(pop, 3, 0.9, gaGen);
        //     Individual p2 = tournamentSelect(pop, 3, 0.9, gaGen);
        //     Individual c1, c2;
        //     pmxCrossover(p1, p2, c1, c2, gaGen);
        //     if (isValidTour(c1, tsp.n)) validCount++;
        //     if (isValidTour(c2, tsp.n)) validCount++;
        // }
        // cout << "Valid children: " << validCount << " out of 2000" << endl;

        // mt19937 gaGen(1);
        // int popSize = 100;
        // vector<Individual> pop = makePopulation(popSize, tsp.n, tsp.dist, gaGen);

        // int validCount = 0;
        // int changedCount = 0;
        // for (int i = 0; i < 1000; i++) {
        //     Individual ind = pop[i % 100];
        //     Individual original = ind;
        //     swapMutation(ind, 0.2, gaGen);

        //     if (isValidTour(ind, tsp.n)) validCount++;
        //     if (ind.tour != original.tour) changedCount++;
        // }
        // cout << "Valid after mutation: " << validCount << " out of 1000" << endl;
        // cout << "Mutated: " << changedCount << " out of 1000 (expect about 200)" << endl;

        // Run the GA and the GA with Elitism
        int popSize = 100;
        int k = 3;
        double p = 0.9;
        double pm = 0.1;
        int totalGens = 1000;
        int E = 2; 
        int Gd = 100;
        int numRuns = 10; // number of runs for each algorithm
        int numEnv = totalGens / Gd; // number of environments
        int gaSeed = 1;
        int dtspSeed = 42;

        // Vectors to store the sum of best tour lengths for each environment across multiple runs
        vector<double> sumBestHistoryGA(numEnv, 0.0);
        vector<double> sumBestHistoryElitism(numEnv, 0.0);


        for (int seed = 1; seed <= numRuns; seed++) {
            vector<double> bestHistoryGA = runGA(tsp, popSize, k, p, pm, totalGens, Gd, seed, dtspSeed);
            vector<double> bestHistoryElitism = runGAElitism(tsp, popSize, k, p, pm, totalGens, Gd, seed, dtspSeed, E);

            // Accumulate the best tour lengths for each environment
            for (int t = 0; t < numEnv; t++) {
                int last = t * Gd + Gd - 1; // index of the last generation in the current environment
                sumBestHistoryGA[t] += bestHistoryGA[last]; // best at the end of each environment
                sumBestHistoryElitism[t] += bestHistoryElitism[last]; // best at the end of each environment
            }
        }
        // vector<double> bestHistoryGA = runGA(tsp, popSize, k, p, pm, totalGens, Gd, gaSeed, dtspSeed);
        // vector<double> bestHistoryElitism = runGAElitism(tsp, popSize, k, p, pm, totalGens, Gd, gaSeed, dtspSeed, E);

        // // Print the first and last generation of every 100 generations
        // for (int t = 0; t < totalGens / Gd; t++) {
        //     int first = t * Gd;
        //     int last = t * Gd + Gd - 1;
        //     cout << "Environment " << t << ":" << endl
        //             << " GA" << ": best at start = " << bestHistoryGA[first] << ", best at end = " << bestHistoryGA[last] << endl 
        //             << " GA with Elitism" << ": best at start = " << bestHistoryElitism[first] << ", best at end = " << bestHistoryElitism[last] << endl;
        // }


        // Print the average best tour lengths for each environment across multiple runs
        for (int t = 0; t < numEnv; t++) {
            cout << "Environment " << t << endl
                    << " GA: average best at end = " << sumBestHistoryGA[t] / numRuns << endl 
                    << " GA with Elitism: average best at end = " << sumBestHistoryElitism[t] / numRuns << endl;
        }
    }
    return 0;
}