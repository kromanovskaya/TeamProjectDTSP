#ifndef GA_H
#define GA_H

#include <vector>
#include <random>
#include "tsp.h"
using namespace std;

struct Individual {
    vector<int> tour; // order of cities
    double length; // tour length in the current environment
    double fitness; // fitness in the current environment (1/1+length)
};

// Calculate length and fitness of one individual for a given distance table
void calculateFitness(Individual& ind, const vector<vector<double>>& dist);

// Makes one random tour of n cities
Individual makeRandomIndividual(int n, mt19937& gen);

// Makes a population of popSize random tours and computes their lengths
vector<Individual> makePopulation(int popSize, int n, const vector<vector<double>>& dist, mt19937& gen);

// Tournament selection
// k = tournament size, p = probability that the best one wins
Individual tournamentSelect(const vector<Individual>& population, int k, double p, mt19937& gen);

// Partially Mapped Crossover
void pmxCrossover(Individual P1, Individual P2, Individual& O1, Individual& O2, mt19937& gen);

// Check if a tour is valid (contains all cities exactly once)
bool isValidTour(Individual ind, int n);

// Swap mutation
void swapMutation(Individual& ind, double pm, mt19937& gen);

// Standard GA
// Returns the best tour length of the population after every generation
vector<double> runGA(const TSP& tsp, int popSize, int k, double p, double pm,
                     int totalGens, int Gd, int gaSeed, int dtspSeed, vector<int>& bestTour);

// GA with elitism
vector<double> runGAElitism(const TSP& tsp, int popSize, int k, double p, double pm,
                     int totalGens, int Gd, int gaSeed, int dtspSeed, int E, vector<int>& bestTour);

// GA with elitism and adaptive mutation
vector<double> runGAAdaptive(const TSP& tsp, int popSize, int k, double p,
                        double plow, double phigh, int Gs, int totalGens, int Gd, int gaSeed, int dtspSeed, int E, vector<int>& bestTour);


#endif