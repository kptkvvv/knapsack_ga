#include "knapsack.hpp"
#include <ctime>
#include <cstdlib>

using namespace std;

void evaluate(Individual& ind, int W, const vector<Item>& items){
    ind.profit = 0;
    ind.weight = 0;
    for (int i = 0; i < items.size(); i++){
        if (ind.genes[i] == 1){
            ind.profit += items[i].value;
            ind.weight += items[i].weight;
        }
    }
    while (ind.weight > W){
        int idx = rand() % items.size();
        if (ind.genes[idx] == 1){
            ind.genes[idx] = 0;
            ind.profit -= items[idx].value;
            ind.weight -= items[idx].weight;
        }
    }
}

void knapsack_ga(int W, const vector<Item>& items, int& best_v, vector<int>& best_sol){
    int n = items.size();
    int pop_size = 60; 
    int generations = 200;
    vector<Individual> population(pop_size);
    best_v = 0;
    for (int i = 0; i < pop_size; i++){
        population[i].genes.assign(n, 0);
        for (int j = 0; j < n; j++)
            population[i].genes[j] = rand() % 2;
        evaluate(population[i], W, items);
    }

    for (int g = 0; g < generations; g++){
        vector<Individual> next_gen;
        int best_in_pop_idx = 0;
        for (int i = 1; i < pop_size; i++){
            if (population[i].profit > population[best_in_pop_idx].profit)
                best_in_pop_idx = i;
        }
        next_gen.push_back(population[best_in_pop_idx]);

        while (next_gen.size() < pop_size){
            int i1 = rand() % pop_size, i2 = rand() % pop_size;
            Individual p1 = (population[i1].profit > population[i2].profit) ? population[i1] : population[i2];
            int i3 = rand() % pop_size, i4 = rand() % pop_size;
            Individual p2 = (population[i3].profit > population[i4].profit) ? population[i3] : population[i4];

            Individual child = p1;
            int split = rand() % n;
            for (int j = split; j < n; j++)
                child.genes[j] = p2.genes[j];

            if (rand() % 100 < 10){
                int m_idx = rand() % n;
                child.genes[m_idx] = 1 - child.genes[m_idx];
            }

            evaluate(child, W, items);
            next_gen.push_back(child);

            if (child.profit > best_v){
                best_v = child.profit;
                best_sol = child.genes;
            }
        }
        population = next_gen;
    }
}