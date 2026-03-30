#ifndef KNAPSACK_HPP
#define KNAPSACK_HPP

#include <vector>
#include <algorithm>

struct Item{
    int id;
    int value;
    int weight;
};

struct Individual{
    std::vector<int> genes;
    int profit;         
    int weight;          
};

void evaluate(Individual& ind, int W, const std::vector<Item>& items);
void knapsack_ga(int W, const std::vector<Item>& items, int& best_v, std::vector<int>& best_sol);

#endif
