#include "ga.h"
#include "tsp.h"
#include <iostream>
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
vector<Individual> makePopulation(int popSize, int n, const vector<vector<double>>& dist, mt19937& gen) {
    vector<Individual> population;
    for (int i = 0; i < popSize; i++) {
        Individual ind = makeRandomIndividual(n, gen); // create a random individual
        calculateFitness(ind, dist); // calculate its length and fitness in the current environment
        population.push_back(ind);
    }
    return population;
}

// Calculate length and fitness of one individual for a given distance table
void calculateFitness(Individual& ind, const vector<vector<double>>& dist) {
    ind.length = tourLength(ind.tour, dist);
    ind.fitness = 1.0 / (1.0 + ind.length);
}


// Tournament selection
Individual tournamentSelect(const vector<Individual>& population, int k, double p, mt19937& gen) {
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
                int temp = tournament[i];
                tournament[i] = tournament[j];
                tournament[j] = temp;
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


// Swap mutation
void swapMutation(Individual& ind, double pm, mt19937& gen) {
    // Generate a random number between 0 and 1
    uniform_real_distribution<double> randomNumber(0.0, 1.0);

    if (randomNumber(gen) < pm) {
        int n = ind.tour.size();
        int i = gen() % n; // random index from 0 to n-1
        int j = gen() % n;
        while (j == i) {
            j = gen() % n; // ensure j is different from i
        }
        if (i > j) { // ensure i < j
            int temp = i;
            i = j;
            j = temp;
        }
        // Swap cities at positions i and j
        int temp = ind.tour[i];
        ind.tour[i] = ind.tour[j];
        ind.tour[j] = temp;
    }
}

// Standard GA
// Returns the best tour length of the population after every generation
// popSize = population size, k = tournament size, p = probability that the best one wins
// pm = mutation probability, totalGens = total number of generations
// Gd = number of generations between environment changes, gaSeed = GA random seed
// dtspSeed = DTSP random seed, used to make new environments
vector<double> runGA(const TSP& tsp, int popSize, int k, double p, double pm,
                     int totalGens, int Gd, int gaSeed, int dtspSeed, vector<int>& bestTour) {
    mt19937 gaGen(gaSeed); // GA random generator
    mt19937 dtspGen(dtspSeed); // DTSP generator 42, used to make new environments

    // Initialize the first environment (t = 0)
    vector<vector<double>> dist = tsp.dist;

    // Initialize population
    vector<Individual> pop = makePopulation(popSize, tsp.n, dist, gaGen);

    // Best history will store the best tour length after each generation
    vector<double> bestHistory;

    for (int g = 0; g < totalGens; g++) {

        // Environment change every Gd generations
        if (g > 0 && g % Gd == 0) {
            dist = makeNextEnvironment(tsp, dtspGen);

            for (int i = 0; i < popSize; i++) {
                // Recalculate length and fitness in the new environment
                calculateFitness(pop[i], dist); 
            }
        }

        // Create a new population using tournament selection, crossover, and mutation
        vector<Individual> newPop;
        int count = 0; // count of children in the new population
        while (count < popSize) {
            // Select two parents using tournament selection
            Individual parent1 = tournamentSelect(pop, k, p, gaGen);
            Individual parent2 = tournamentSelect(pop, k, p, gaGen);

            // Create two offspring using PMX crossover
            Individual child1, child2;
            pmxCrossover(parent1, parent2, child1, child2, gaGen);

            // Apply swap mutation to the offspring
            swapMutation(child1, pm, gaGen);
            swapMutation(child2, pm, gaGen);

            // Calculate length and fitness of the offspring in the current environment
            calculateFitness(child1, dist);
            calculateFitness(child2, dist);

            // Add the offspring to the new population
            newPop.push_back(child1);
            count++;
            if (count < popSize) {
                newPop.push_back(child2);
                count++;
            }
        }
        pop = newPop;

        // Record the best tour length in the current population
        double best = pop[0].length;
        for (int i = 1; i < popSize; i++) {
            if (pop[i].length < best) 
            {
                best = pop[i].length;
            }
        }
        bestHistory.push_back(best);
    }

    // Find the best tour in the final population
    int bestIdx = 0;
    for (int i = 1; i < popSize; i++) {
        if (pop[i].length < pop[bestIdx].length) {
            bestIdx = i;
        }
    }
    bestTour = pop[bestIdx].tour;

    return bestHistory;
}


// GA with elitism
vector<double> runGAElitism(const TSP& tsp, int popSize, int k, double p, double pm,
                     int totalGens, int Gd, int gaSeed, int dtspSeed, int E, vector<int>& bestTour) {
    mt19937 gaGen(gaSeed); // GA random generator
    mt19937 dtspGen(dtspSeed); // DTSP generator 42, used to make new environments

    // Initialize the first environment (t = 0)
    vector<vector<double>> dist = tsp.dist;

    // Initialize population
    vector<Individual> pop = makePopulation(popSize, tsp.n, dist, gaGen);

    // Best history will store the best tour length after each generation
    vector<double> bestHistory;

    for (int g = 0; g < totalGens; g++) {

        // Environment change every Gd generations
        if (g > 0 && g % Gd == 0) {
            dist = makeNextEnvironment(tsp, dtspGen);

            for (int i = 0; i < popSize; i++) {
                // Recalculate length and fitness in the new environment
                calculateFitness(pop[i], dist); 
            }
        }

        // Create a new population using tournament selection, crossover, and mutation
        vector<Individual> newPop;
        int count = 0; // count of children in the new population

        // Elitism
        // Sort and copy the top E (sort list of positions for speed)
        vector<int> order;
        for (int i = 0; i < popSize; i++) {
            order.push_back(i);
        }
        for (int i = 0; i < popSize - 1; i++) {
            for (int j = i + 1; j < popSize; j++) {
                if (pop[order[j]].fitness > pop[order[i]].fitness) {
                    int temp = order[i];
                    order[i] = order[j];
                    order[j] = temp;
                }
            }
        }
        for (int i = 0; i < E; i++) {
            newPop.push_back(pop[order[i]]);
            count++;
        }



        while (count < popSize) {
            // Select two parents using tournament selection
            Individual parent1 = tournamentSelect(pop, k, p, gaGen);
            Individual parent2 = tournamentSelect(pop, k, p, gaGen);

            // Create two offspring using PMX crossover
            Individual child1, child2;
            pmxCrossover(parent1, parent2, child1, child2, gaGen);

            // Apply swap mutation to the offspring
            swapMutation(child1, pm, gaGen);
            swapMutation(child2, pm, gaGen);

            // Calculate length and fitness of the offspring in the current environment
            calculateFitness(child1, dist);
            calculateFitness(child2, dist);

            // Add the offspring to the new population
            newPop.push_back(child1);
            count++;
            if (count < popSize) {
                newPop.push_back(child2);
                count++;
            }
        }
        pop = newPop;

        // Record the best tour length in the current population
        double best = pop[0].length;
        for (int i = 1; i < popSize; i++) {
            if (pop[i].length < best) 
            {
                best = pop[i].length;
            }
        }
        bestHistory.push_back(best);
    }
    // Find the best tour in the final population
    int bestIdx = 0;
    for (int i = 1; i < popSize; i++) {
        if (pop[i].length < pop[bestIdx].length) {
            bestIdx = i;
        }
    }
    bestTour = pop[bestIdx].tour;

    return bestHistory;
}

// GA with elitism and adaptive mutation
vector<double> runGAAdaptive(const TSP& tsp, int popSize, int k, double p,
                             double plow, double phigh, int Gs, int totalGens, int Gd, int gaSeed, int dtspSeed, int E, vector<int>& bestTour) {
    mt19937 gaGen(gaSeed); // GA random generator
    mt19937 dtspGen(dtspSeed); // DTSP generator 42, used to make new environments

    // Initialize the first environment (t = 0)
    vector<vector<double>> dist = tsp.dist;

    // Initialize population
    vector<Individual> pop = makePopulation(popSize, tsp.n, dist, gaGen);

    // Best history will store the best tour length after each generation
    vector<double> bestHistory;


    // Adaptive mutation parameters
    double pm = plow; // initial mutation probability
    int noImprove = 0; // counter for generations without improvement
    int highGens = 0; // how many generations used high mutation probability (used for analysis)
    double bestPrev = pop[0].length; // best length in the previous generation
    for (int i = 1; i < popSize; i++) { 
        // find the best length in the initial population
        if (pop[i].length < bestPrev) 
        {
            bestPrev = pop[i].length;
        }
    }


    for (int g = 0; g < totalGens; g++) {

        // Environment change every Gd generations
        if (g > 0 && g % Gd == 0) {
            dist = makeNextEnvironment(tsp, dtspGen);

            for (int i = 0; i < popSize; i++) {
                // Recalculate length and fitness in the new environment
                calculateFitness(pop[i], dist); 
            }

            // Reset adaptive mutation parameters after environment change
            pm = plow;
            noImprove = 0;
            bestPrev = pop[0].length;
            for (int i = 1; i < popSize; i++) {
                if (pop[i].length < bestPrev) 
                {
                    bestPrev = pop[i].length; 
                }
            }
        }

        // Count how many generations used high mutation probability
        if (pm == phigh) {
            highGens++;
        }

        // Create a new population using tournament selection, crossover, and mutation
        vector<Individual> newPop;
        int count = 0; // count of children in the new population

        // Elitism
        // Sort and copy the top E (sort list of positions for speed)
        vector<int> order;
        for (int i = 0; i < popSize; i++) {
            order.push_back(i);
        }
        for (int i = 0; i < popSize - 1; i++) {
            for (int j = i + 1; j < popSize; j++) {
                if (pop[order[j]].fitness > pop[order[i]].fitness) {
                    int temp = order[i];
                    order[i] = order[j];
                    order[j] = temp;
                }
            }
        }
        for (int i = 0; i < E; i++) {
            newPop.push_back(pop[order[i]]);
            count++;
        }



        while (count < popSize) {
            // Select two parents using tournament selection
            Individual parent1 = tournamentSelect(pop, k, p, gaGen);
            Individual parent2 = tournamentSelect(pop, k, p, gaGen);

            // Create two offspring using PMX crossover
            Individual child1, child2;
            pmxCrossover(parent1, parent2, child1, child2, gaGen);

            // Apply swap mutation to the offspring
            swapMutation(child1, pm, gaGen); // pm is adapptive now
            swapMutation(child2, pm, gaGen);

            // Calculate length and fitness of the offspring in the current environment
            calculateFitness(child1, dist);
            calculateFitness(child2, dist);

            // Add the offspring to the new population
            newPop.push_back(child1);
            count++;
            if (count < popSize) {
                newPop.push_back(child2);
                count++;
            }
        }
        pop = newPop;

        // Record the best tour length in the current population
        double best = pop[0].length;
        for (int i = 1; i < popSize; i++) {
            if (pop[i].length < best) 
            {
                best = pop[i].length;
            }
        }
        bestHistory.push_back(best);

        // Update adaptive mutation parameters
        if (best < bestPrev) {
            noImprove = 0; // reset counter if there is improvement
            bestPrev = best; // update the best length
        } else {
            noImprove++; // increment counter if no improvement
        }
        if (noImprove >= Gs) {
            pm = phigh; 
        } else {
            pm = plow; 
        }
    }
    // Find the best tour in the final population
    int bestIdx = 0;
    for (int i = 1; i < popSize; i++) {
        if (pop[i].length < pop[bestIdx].length) {
            bestIdx = i;
        }
    }
    bestTour = pop[bestIdx].tour;

    return bestHistory;
}