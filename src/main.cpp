#include <iostream>
#include <fstream>
#include <ctime>
#include <cmath>
#include "tsp.h"
#include "ga.h"
using namespace std;

int main() {
    string files[4] = {"berlin52", "kroA100", "kroA200", "pcb442"};
    string names[3] = {"Standard", "Elitism", "Adaptive"};

    int popSize = 150, k = 3, E = 3, Gs = 15;
    double p = 0.9, pm = 0.1;
    int totalGens = 1000, Gd = 100;
    int numRuns = 30, dtspSeed = 42;
    double plow = 0.1, phigh = 0.3; // for adaptive mutation

    ofstream bestFile("results/best_lengths.csv");
    bestFile << "instance,config,best_length" << endl;

    for (int i = 0; i < 4; i++) {
        TSP tsp;
        loadTSP("data/" + files[i] + ".tsp", tsp);
        cout << "Instance " << files[i] << endl;

        // sumHistory[c][g] = sum over runs of the best length at generation g
        vector<vector<double>> sumHistory(3, vector<double>(totalGens, 0.0));

        for (int c = 0; c < 3; c++) {
            vector<double> finals;      // final best length of each run
            double totalTime = 0;
            vector<int> bestTour;       // best tour over all 30 runs
            double bestLen = 1e18;

            for (int r = 0; r < numRuns; r++) {
                int seed = 101 + r;
                vector<int> tour;
                vector<double> h;

                clock_t start = clock();
                if (c == 0)
                    h = runGA(tsp, popSize, k, p, pm, totalGens, Gd, seed, dtspSeed, tour);
                else if (c == 1)
                    h = runGAElitism(tsp, popSize, k, p, pm, totalGens, Gd, seed, dtspSeed, E, tour);
                else
                    h = runGAAdaptive(tsp, popSize, k, p, plow, phigh, Gs, totalGens, Gd, seed, dtspSeed, E, tour);
                totalTime = totalTime + double(clock() - start) / CLOCKS_PER_SEC;

                finals.push_back(h[totalGens - 1]);
                if (h[totalGens - 1] < bestLen) {
                    bestLen = h[totalGens - 1];
                    bestTour = tour;
                }
                for (int g = 0; g < totalGens; g++) {
                    sumHistory[c][g] = sumHistory[c][g] + h[g];
                }
            }

            // statistics
            double sum = 0, best = finals[0];
            for (int r = 0; r < numRuns; r++) {
                sum = sum + finals[r];
                if (finals[r] < best) best = finals[r];
            }
            double mean = sum / numRuns;
            double var = 0;
            for (int r = 0; r < numRuns; r++) {
                var = var + (finals[r] - mean) * (finals[r] - mean);
            }
            double sd = sqrt(var / (numRuns - 1));
            cout << "  " << names[c] << ": best = " << best << ", mean = " << mean
                 << ", std = " << sd << ", time/run = " << totalTime / numRuns << " s" << endl;

            // save the best tour of the 30 runs (x,y in visiting order)
            bestFile << files[i] << "," << names[c] << "," << bestLen << endl;
            ofstream tourFile("results/tour_" + files[i] + "_" + names[c] + ".csv");
            tourFile << "x,y" << endl;
            for (int j = 0; j < tsp.n; j++) {
                tourFile << tsp.x[bestTour[j]] << "," << tsp.y[bestTour[j]] << endl;
            }
        }

        // save the average convergence data for the plots
        ofstream conv("results/convergence_" + files[i] + ".csv");
        conv << "generation,Standard,Elitism,Adaptive" << endl;
        for (int g = 0; g < totalGens; g++) {
            conv << g;
            for (int c = 0; c < 3; c++) {
                conv << "," << sumHistory[c][g] / numRuns;
            }
            conv << endl;
        }
    }
    return 0;
}