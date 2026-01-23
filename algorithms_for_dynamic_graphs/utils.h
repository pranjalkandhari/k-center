
#pragma once
#include <bits/stdc++.h>
#include "../algorithms_for_static_graphs/common_functions.h"
#include "common_functions.h"
using namespace std;


// k_bounded_static_2_1_ruling: Taken from 'Dynamic algorithms for k-center on graphs' [Cruciani Et al.]. Page: 19
// Also, this algorithm STOPS if MIS size > k as then MIS is no longer needed for the k-centers problem
set<int> k_valid_static_2_1_ruling(vector<vector<pair<int, double>>> &graph, double r, int k) {
    set<int> covered_elements;
    set<int> MIS;

    // vector<int> order(graph.size());
    // iota(order.begin(), order.end(), 0);

    // std::mt19937 rng(std::random_device{}());
    // std::shuffle(order.begin(), order.end(), rng);

    // stack<int> order_stack;
    // for (int i=0; i<graph.size(); i++) {
    //     order_stack.push(order[i]);
    // }


    for (int node_i =0; node_i<graph.size() && covered_elements.size() < graph.size(); node_i++) {
        
        // int node = order_stack.top();
        // order_stack.pop();

        int node = node_i;
        
        if (covered_elements.find(node) != covered_elements.end()) {
            // node is already covered
            continue;
        }
        if (MIS.size() > k) {
            return MIS;
        }

        // Now the node is not covered and MIS.size() < k.
        // So we add node to MIS and run Dijstra from node
        MIS.insert(node);
        covered_elements.insert(node);
        vector<double> distances(graph.size(), numeric_limits<double>::infinity());
        dijkstra(graph, node, distances);

        // Now adding elements with distance <= r from node in covered_elements
        for (int i=0; i<graph.size(); i++) {
            if (distances[i] <= r) {
                covered_elements.insert(i);
            }
        }
    }

    return MIS;
}


void print_first_10_nodes(const vector<vector<pair<int, double>>> &graph) {
    int limit = min(10, (int)graph.size());
    for (int u = 0; u < limit; ++u) {
        cout << "Node " << u << ": ";
        for (auto [v, w] : graph[u]) {
            cout << "(" << v << ", " << w << ") ";
        }
        cout << '\n';
    }
}


void print_first_n_and_size(const set<int> &s, int n) {
    cout << "Set size: " << s.size() << '\n';

    int cnt = 0;
    for (int x : s) {
        if (cnt == n) break;
        cout << x << " ";
        cnt++;
    }
    cout << '\n';
}

int rand_between_0_n(int n) {
    static std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<int> dist(0, n);
    return dist(rng);
}


void shuffle_vector(vector<int> &arr) {
    // Create a random device and a random number generator
    std::random_device rd; // Seed generator
    std::mt19937 rng(rd()); // Random number generator

    // Shuffle the vector
    std::shuffle(arr.begin(), arr.end(), rng);
}