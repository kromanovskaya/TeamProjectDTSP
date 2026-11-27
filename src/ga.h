#ifndef GA_H
#define GA_H

#include <vector>
#include <random>
using namespace std;

struct Individual {
    vector<int> tour; // order of cities
    double length; // tour length in the current environment
};

// Makes one random tour of n cities
Individual makeRandomIndividual(int n, mt19937& gen);

// Makes a population of popSize random tours and computes their lengths
vector<Individual> makePopulation(int popSize, int n, vector<vector<double>> dist, mt19937& gen);

#endif