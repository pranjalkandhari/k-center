// The terminology in this file is taken from the paper:
// Dynamic algorithms for k-center on graphs [Cruciani Et al.]. Page: 31
#include <bits/stdc++.h>
#include "../algorithms_for_static_graphs/common_functions.h"
#include "common_functions.h"
#include "utils.h"
using namespace std;

// This accepts graph with super node
// Supder node with largest node id: graph.size()-1
set<int> simulate_gonzalez(vector<vector<pair<int, double>>> &graph_with_super_node, int k) {
    
    if (graph_with_super_node.size() <= k) {
        return set<int>();
    }
    
    set<int> C;
    int super_node = graph_with_super_node.size() - 1;

    for (int i=1; i<=k; i++) {
        int c = 0;
        if (i == 1) {
            c = rand_between_0_n(super_node-1);
        } else {
            vector<double> distances(graph_with_super_node.size(), numeric_limits<double>::infinity());
            dijkstra(graph_with_super_node, super_node, distances);
            double max_distance = 0;
            for (int node=0; node<graph_with_super_node.size(); node++) {
                if (distances[node] > max_distance) {
                    max_distance = distances[node];
                    c = node;
                }
            }
        }
        graph_with_super_node[super_node].push_back(make_pair(c, 1));
        graph_with_super_node[c].push_back(make_pair(super_node, 1));
        C.insert(c);
    }
    return C;
}

set<int> find_k_centers_on_update (vector<vector<pair<int, double>>> &graph, int k) {
    // Update D here
    
    vector<vector<pair<int, double>>> graph_with_super_node = graph;
    graph_with_super_node.push_back(vector<pair<int, double>>());

    return simulate_gonzalez(graph_with_super_node, k);
}
