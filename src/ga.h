#ifndef GA_H
#define GA_H

#include <vector>
#include <random>
using namespace std;

struct Individual {
    vector<int> tour; // order of cities
    double length; // tour length in the current environment
    double fitness; // fitness in the current environment (1/1+length)
};

// Calculate length and fitness of one individual for a given distance table
void calculateFitness(Individual& ind, vector<vector<double>> dist);

// Makes one random tour of n cities
Individual makeRandomIndividual(int n, mt19937& gen);

// Makes a population of popSize random tours and computes their lengths
vector<Individual> makePopulation(int popSize, int n, vector<vector<double>> dist, mt19937& gen);

// Tournament selection
// k = tournament size, p = probability that the best one wins
Individual tournamentSelect(vector<Individual> population, int k, double p, mt19937& gen);

// Partially Mapped Crossover
void pmxCrossover(Individual P1, Individual P2, Individual& O1, Individual& O2, mt19937& gen);

// Check if a tour is valid (contains all cities exactly once)
bool isValidTour(Individual ind, int n);

#endif