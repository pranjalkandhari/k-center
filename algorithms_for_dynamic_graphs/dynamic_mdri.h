// The terminology in this file is taken from the Algorithm 2 of the paper:
// On the Fine-Grained Complexity of Approximating k-Center in Sparse Graphs [Abboud Et al.]. Page: 5 (page 149)
#include <bits/stdc++.h>
#include "../algorithms_for_static_graphs/common_functions.h"
#include "common_functions.h"
using namespace std;


// find_k_centers_with_new_node find the k_centers using dynamic mdri algorithm
// new node is the node with the maximum value = graph.size() - 1
set<int> dynamic_mdri_k_centers_with_new_node (vector<vector<pair<int, double>>> &graph, int k, double epsilon, map<double, set<int>> &r_mdri_map) {
    
    int new_node = graph.size() - 1;
    set<int> k_centers;
    double r = 1.0;
    int max_valid_size = 0;

    std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<int> dist(0, graph.size() - 1);

    double selected_r = 0;
    // Run the loop for till r <= nW
    for (int i=0; i<100; i++) {

        if (r_mdri_map.find(r) == r_mdri_map.end()) {
            r_mdri_map[r] = set<int>{0};
        }

        set<int>& mdri_set = r_mdri_map[r];

        if (mdri_set.size() == 1) {
            mdri_set.clear();
            mdri_set.insert(dist(rng));
        }
        // cout<<"r: "<<r<<endl;
        double current_r = r;
        r *= (1+epsilon);
        
        // cout<<"mdri_set.size(): "<<mdri_set.size()<<endl;
        if (mdri_set.size() <= k) {
            vector<double> distances_from_new_node(graph.size(), numeric_limits<double>::infinity());
            dijkstra(graph, new_node, distances_from_new_node);
            double distance_inserted = -1;
            bool to_insert = true;
            for (int element: mdri_set) {
                distance_inserted = distances_from_new_node[element];
                if (distances_from_new_node[element] <= r) {
                    to_insert = false;
                    break;
                }
            }

            if (to_insert) {
                cout<<"TO_INSERT!"<<endl;
                cout<<"distance_inserted: "<<distance_inserted<<endl;
                mdri_set.insert(new_node);
                cout<<"-----"<<endl;
            }
        }

        if (mdri_set.size() <= k && mdri_set.size() > max_valid_size) {
            k_centers = mdri_set;
            max_valid_size = mdri_set.size();
            selected_r = current_r;
        }
        // cout<<"------"<<endl;
    }
    // cout<<"selected_r: "<<selected_r<<endl;
    return k_centers;
}
