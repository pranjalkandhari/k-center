// The terminology in this file is taken from the paper:
// Dynamic algorithms for k-center on graphs [Cruciani Et al.]. Page: 31
#include <bits/stdc++.h>
#include "../algorithms_for_static_graphs/common_functions.h"
#include "common_functions.h"
#include "utils.h"
using namespace std;

// This accepts graph with super node
// Supder node with largest node id: graph.size()-1
set<int> simulate_gonzalez(vector<vector<pair<int, double>>> &graph_with_super_node, int k, bool use_bfs_for_distance = false) {
    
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
            
            if (use_bfs_for_distance) {
                find_bfs_distances(graph_with_super_node, super_node, distances);
            } else {
                dijkstra(graph_with_super_node, super_node, distances);
            }
            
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

set<int> find_k_centers_on_update (vector<vector<pair<int, double>>> &graph, int k, bool use_bfs_for_distance = false) {
    // Update D here
    
    // vector<vector<pair<int, double>>> graph_with_super_node = graph;
    int super_node = graph.size();
    graph.push_back(vector<pair<int, double>>());

    set<int> C = simulate_gonzalez(graph, k, use_bfs_for_distance);

    // Now removing the super node:
    if (!graph.empty()) {
        graph.pop_back();
    }
    // Removing the nodes containing the super node:
    for (int node : C) {
        // 1. Identify: Find all iterators that have super_node
        std::vector<std::vector<std::pair<int, double>>::iterator> to_remove;
        
        for (auto it = graph[node].begin(); it != graph[node].end(); ++it) {
            if (it->first == super_node) {
                to_remove.push_back(it);
            }
        }

        // 2. Remove: Iterate backwards through the collected iterators
        for (auto it = to_remove.rbegin(); it != to_remove.rend(); ++it) {
            graph[node].erase(*it);
        }
    }

    return C;
}
