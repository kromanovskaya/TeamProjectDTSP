# Adaptive GA with Elitism for Dynamic TSP (COSC 3330)

Build and run (from the project folder):

    mkdir -p build results
    g++ -std=c++17 -O2 src/main.cpp src/tsp.cpp src/ga.cpp -o build/dtsp
    ./build/dtsp
    python3 python_plot/plots.py

Parameters: N=150, tournament k=3, p=0.9, PMX crossover, swap mutation,
E=3, fixed pm=0.1 (Standard, Elitism), adaptive plow=0.1, phigh=0.3, Gs=15,
Gd=100, 1000 generations (10 environments), DTSP seed 42, GA seeds 101-130.
