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
    ind.fitness = 0; // fitness will be computed later
    return ind;
}

// Makes a population of popSize random tours and computes their lengths
vector<Individual> makePopulation(int popSize, int n, vector<vector<double>> dist, mt19937& gen) {
    vector<Individual> population;
    for (int i = 0; i < popSize; i++) {
        Individual ind = makeRandomIndividual(n, gen); // create a random individual
        calculateFitness(ind, dist); // calculate its length and fitness in the current environment
        population.push_back(ind);
    }
    return population;
}

// Calculate length and fitness of one individual for a given distance table
void calculateFitness(Individual& ind, vector<vector<double>> dist) {
    ind.length = tourLength(ind.tour, dist);
    ind.fitness = 1.0 / (1.0 + ind.length);
}


// Tournament selection
Individual tournamentSelect(vector<Individual> population, int k, double p, mt19937& gen) {
    int popSize = population.size();

    // Randomly select k individuals by position in the population
    vector<int> tournament;
    for (int i = 0; i < k; i++) {
        tournament.push_back(gen() % popSize); // random index from 0 to popSize - 1
    }

    // Sort the tournament by fitness in descending order (best first)
    for (int i = 0; i < k - 1; i++) {
        for (int j = i + 1; j < k; j++) {
            if (population[tournament[j]].fitness > population[tournament[i]].fitness) {
                Individual temp = population[tournament[i]];
                population[tournament[i]] = population[tournament[j]];
                population[tournament[j]] = temp;
            }
        }
    }

    // Generate a random number between 0 and 1
    uniform_real_distribution<double> randomNumber(0.0, 1.0);
    double r = randomNumber(gen);

    // Return the best one with probability p
    if (r < p) {
        return population[tournament[0]]; // best one
    }

    // Or return a random one from the rest of the tournament
    int randomIndex = gen() % (k - 1) + 1; // random index from 1 to k-1
    return population[tournament[randomIndex]];
}

// Partially Mapped Crossover
void pmxCrossover(Individual P1, Individual P2, Individual& O1, Individual& O2, mt19937& gen) {
    int n = P1.tour.size();

    // Randomly select two crossover points
    int k1 = gen() % n; // random index from 0 to n-1
    int k2 = gen() % n;
    while (k2 == k1) {
        k2 = gen() % n; // ensure k2 is different from k1
    }
    if (k1 > k2) {
        int temp = k1;
        k1 = k2;
        k2 = temp;
    }

    // Initialize offspring tours with -1 (indicating unassigned cities)
    O1.tour = vector<int>(n, -1);
    O2.tour = vector<int>(n, -1);

    // Create mapping for the crossover segment
    vector<int> M(n, -1); // mapping from P1 to P2
    vector<int> Minv(n, -1); // mapping from P2 to P1

    // Flag to indicate if a city is already in the crossover segment
    vector<bool> inO1(n, false);
    vector<bool> inO2(n, false);

    // Fill the mapping for the crossover segment
    for (int i = k1; i <= k2; i++) {
        O1.tour[i] = P1.tour[i];
        O2.tour[i] = P2.tour[i];
        M[P1.tour[i]] = P2.tour[i];
        Minv[P2.tour[i]] = P1.tour[i];
        inO1[P1.tour[i]] = true;
        inO2[P2.tour[i]] = true;
    }

    // Apply the mapping to the offspring outside the crossover segment
    for (int i = 0; i < n; i++) {
        if ( i >= k1 && i <= k2) continue; // skip the crossover segment

            // For O1 
            int x = P2.tour[i];
            while (inO1[x]) {
                x = M[x];
            }
            O1.tour[i] = x;

            // For O2
            int y = P1.tour[i];
            while (inO2[y]) {
                y = Minv[y];
            }
            O2.tour[i] = y;
        }
    
    // Set lengths and fitness to 0, they will be computed later
    O1.length = 0; 
    O1.fitness = 0; 
    O2.length = 0; 
    O2.fitness = 0;
}

// Check if a tour is valid (contains all cities exactly once)
bool isValidTour(Individual ind, int n) {
    if (ind.tour.size() != n) return false; // check size
    
    vector<bool> visited(n, false);
    for (int i = 0; i < n; i++) {
        int city = ind.tour[i];
        if (city < 0 || city >= n) return false; // not a real city index (out of bounds)
        if (visited[city]) return false; // repeated city (already visited)
        visited[city] = true;
    }
    return true;
}
