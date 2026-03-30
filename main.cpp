#include <iostream>
#include <vector>
#include <fstream>
#include "knapsack.hpp"

using namespace std;

int main(){
    srand(0);
    ifstream in("ks_200_1");
    int n, W;
    in >> n >> W;
    vector<Item> items(n);
    for (int i = 0; i < n; i++){
        items[i].id = i;
        in >> items[i].value >> items[i].weight;
    }

    int best_v = 0;
    vector<int> best_sol(n, 0);

    knapsack_ga(W, items, best_v, best_sol);
    long long total_w = 0;
    for(int i = 0; i < n; i++) {
        if (best_sol[i]) total_w += items[i].weight;
    }
    cout << "value: " << best_v << " weight: " << total_w << " (capacity: " << W << ")" << endl;
    return 0;
}