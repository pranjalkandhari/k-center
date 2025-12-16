// This file has functions to compute metrics for the k_center runs (updates).
#include <bits/stdc++.h>
#include "../algorithms_for_static_graphs/common_functions.h"
using namespace std;

pair<double, int> find_maximum_distance_and_node (vector<vector<pair<int, double>>> &graph, set<int> k_centers, 
vector<double> &distances, bool run_dijkstra = false) {

    if (run_dijkstra) {
        for (int center: k_centers) {
            dijkstra(graph, center, distances);
        }
    }

    double max_distance = 0;
    int max_distance_node = -1;

    for (int node = 0; node<graph.size(); node++) {
        if (distances[node] > max_distance) {
            max_distance = distances[node];
            max_distance_node = node;
        }
    }

    return make_pair(max_distance, max_distance_node);
}


double find_average_distance(vector<vector<pair<int, double>>> &graph, set<int> k_centers, 
vector<double> &distances, bool run_dijkstra = false) {
    
    if (graph.size() == 0) {
        return 0;
    }    
    
    if (run_dijkstra) {
        for (int center: k_centers) {
            dijkstra(graph, center, distances);
        }
    }

    double total_distance = 0;
    for (double distance: distances) {
        total_distance += distance;
    }
    return (total_distance/graph.size());
}
