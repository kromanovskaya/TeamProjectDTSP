#include "ga.h"
#include "tsp.h"
using namespace std;

// Makes one random tour of n cities
Individual makeRandomIndividual(int n, mt19937& gen) {
    Individual ind;
    for (int i = 0; i < n; i++) {
        ind.tour.push_back(i); // 0, 1, 2, ..., n-1
    }
    // swap each position with a random position
    for (int i = 0; i < n; i++) {
        int j = gen() % n; // random position from 0 to n-1
        int temp = ind.tour[i];
        ind.tour[i] = ind.tour[j];
        ind.tour[j] = temp;
    }
    ind.length = 0; // length will be computed later
    return ind;
}

// Makes a population of popSize random tours and computes their lengths
vector<Individual> makePopulation(int popSize, int n, vector<vector<double>> dist, mt19937& gen) {
    vector<Individual> population;
    for (int i = 0; i < popSize; i++) {
        Individual ind = makeRandomIndividual(n, gen); // create a random individual
        ind.length = tourLength(ind.tour, dist); // compute its length in the current environment
        population.push_back(ind);
    }
    return population;
}