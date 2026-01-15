#include <bits/stdc++.h>
#include "../algorithms_for_static_graphs/common_functions.h"
#include "../algorithms_for_static_graphs/alpha_approximate_gonzalez.h"
#include "common_functions.h"
#include "utils.h"
using namespace std;

struct DATA_DYNAMIC_ALPHA_GON {
    
    set<int> k_centers; // These k centers are nodes in the original graph.
    double max_distance; // Max distance from the k_centers: this is the answer to the k-center problems
    int super_node; // Super node contains all k_centers

    // The augmented graph has super_node
    vector<vector<pair<int, double>>> augmented_graph;
    
    // Constructor:
    DATA_DYNAMIC_ALPHA_GON(int max_graph_size) {
        max_distance = 0;
        super_node = max_graph_size;
        augmented_graph = vector<vector<pair<int, double>>>(super_node+1, vector<pair<int, double>>());
    }

    // is_max_distance_changed tells if max distance has changed and also updates the max distance.
    bool is_max_distance_changed (int valid_size) {

        double new_max_distance = 0;

        vector<double> distances(augmented_graph.size(), numeric_limits<double>::infinity());
        dijkstra(augmented_graph, super_node, distances);
        
        for (int i=0; i<valid_size; i++) {
            double distance = distances[i];
            if (distance != numeric_limits<double>::infinity() && distance > new_max_distance) {
                new_max_distance = distance;
            }
        }

        bool change = (new_max_distance != max_distance);
        max_distance = new_max_distance;
        return change;
    }

    void form_new_augmented_graph(vector<vector<pair<int, double>>> &graph) {
        
        augmented_graph = vector<vector<pair<int, double>>>(super_node+1, vector<pair<int, double>>());
        max_distance = 0;

        for (int i=0; i<graph.size(); i++) {
            for (int j=0; j<graph[i].size(); j++) {
                
                int a = i;
                int b = graph[i][j].first;
                double weight = graph[i][j].second;

                if (k_centers.find(a) != k_centers.end()) {
                    a = super_node;
                }

                if (k_centers.find(a) != k_centers.end()) {
                    b = super_node;
                }

                if (a != b) { // Avoiding self loops
                    augmented_graph[a].push_back(make_pair(b, weight));
                    augmented_graph[b].push_back(make_pair(a, weight));
                }
            }
        }

        is_max_distance_changed(graph.size()); // To update the max distance
    }

    void reset (vector<vector<pair<int, double>>> &graph, int k) {
        if (graph.size() < k) {
            return;
        }
        k_centers = alpha_approximate_gonzalez_algorithm(graph, k);
        form_new_augmented_graph(graph);
    }

    void incremental_update (vector<vector<pair<int, double>>> &graph, int k) {
        int added_node = graph.size()-1;

        // Adding edges to the new node in the augmented graph:
        for (int i=0; i<graph[added_node].size(); i++) {
            int a = added_node;
            int b = graph[added_node][i].first;
            double weight = graph[added_node][i].second;

            augmented_graph[a].push_back(make_pair(b, weight));
            augmented_graph[b].push_back(make_pair(a, weight));
        }

        if (k_centers.size() == 0 || is_max_distance_changed(graph.size())) {
            // Is max distance changes we run the alpha_approximate_gonzalez_algorithm again
            reset(graph, k);
        }
    }

    void decremental_update (vector<vector<pair<int, double>>> &graph, int k) {
        
        int deleted_node = graph.size();
        // Removing deleted node from the augmented graph:
        augmented_graph[deleted_node].clear();

        // Deleting the edges from the deleted node
        for (int node=0; node<graph.size(); node++) {
            for (int i=0; i<graph[node].size(); ) {
                if (graph[node][i].first == deleted_node) {
                    graph[node].erase(graph[node].begin() + i);
                } else {
                    i++;
                }
            }
        }

        if (k_centers.size() == 0 || k_centers.find(deleted_node) != k_centers.end() || is_max_distance_changed(graph.size())) {
            // Is max distance changes we run the alpha_approximate_gonzalez_algorithm again
            reset(graph, k);
        }
    }
};
