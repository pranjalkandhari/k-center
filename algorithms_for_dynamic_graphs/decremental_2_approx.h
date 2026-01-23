// The terminology in this file is taken from the paper:
// Dynamic algorithms for k-center on graphs [Cruciani Et al.]. Page: 19, 30
#include <bits/stdc++.h>
#include "../algorithms_for_static_graphs/common_functions.h"
#include "../algorithms_for_static_graphs/mdri.h"
#include "common_functions.h"
#include "decremental_algorithm.h"
#include "utils.h"
using namespace std;

struct Decremental_two_approx_data {
    set<int> distance_r_ind_set;
    double r;

    map<int, int> node_to_center_map;
    map<int, set<int>> center_to_nodes_map;

    Decremental_two_approx_data(vector<vector<pair<int, double>>> &full_graph, double r_approx, int k) {

        vector<int> T_list; // Set of elements that not yet processed. That is all elements at the beginning.
        for (int i=0; i<full_graph.size(); i++) { // Adding all elements to T.
            T_list.push_back(i);
        }
        shuffle_vector(T_list);
        
        r = r_approx;

        mdri_with_T_initiated(full_graph, r, T_list, distance_r_ind_set, node_to_center_map, center_to_nodes_map);
    }
};


set<int> decremental_2_approx_after_deleted_node(vector<vector<pair<int, double>>> &full_graph,
    vector<vector<pair<int, double>>> &graph, int k, double epsilon, 
    map<double, Decremental_two_approx_data> &r_data_map, 
    map<set<int>, set<int>> &map_complete_k_centers, double min_r, double max_r) {
    // cout<<"decremental_k_centers_after_deleted_node"<<endl;
    // print_first_10_nodes(graph);
    int deleted_node = graph.size();
    
    set<int> k_centers;
    double r = 1.0;
    
    int max_valid_size = 0;

    for (int i=0; i<200 && r<max_r; i++) {
        
        auto it = r_data_map.find(r);
        if (it == r_data_map.end()) {
            it = r_data_map.try_emplace(r, full_graph, r, k).first;
        }
        Decremental_two_approx_data& decremental_two_approx_data = it->second;

        if (decremental_two_approx_data.distance_r_ind_set.find(deleted_node) != decremental_two_approx_data.distance_r_ind_set.end()) {
            
            decremental_two_approx_data.distance_r_ind_set.erase(deleted_node);
            // The deleted node was part of the distance r independent set.
            // So we need to update the distance r independent set to preserve it's maximality.
            set<int> T_set = decremental_two_approx_data.center_to_nodes_map[deleted_node];
            decremental_two_approx_data.center_to_nodes_map.erase(deleted_node);
            T_set.erase(deleted_node);
            
            vector<int> T_list;
            for (int node: T_set) {
                if (node < graph.size()) {
                    T_list.push_back(node);
                }
                
            }

            shuffle_vector(T_list);

            mdri_with_T_initiated(graph, r, T_list, decremental_two_approx_data.distance_r_ind_set,
            decremental_two_approx_data.node_to_center_map, decremental_two_approx_data.center_to_nodes_map);
        } else {
            // Non center is deleted so we delete it from the centers node
            int center = decremental_two_approx_data.node_to_center_map[deleted_node];
            decremental_two_approx_data.center_to_nodes_map[center].erase(deleted_node);
        }
        // We dont need updates as we take the maximum size <= k. So if size is not maximum we will not choose that r.

        if (decremental_two_approx_data.distance_r_ind_set.size() <= k && decremental_two_approx_data.distance_r_ind_set.size() > max_valid_size) {
            k_centers = decremental_two_approx_data.distance_r_ind_set;
            max_valid_size = decremental_two_approx_data.distance_r_ind_set.size();
        }
        r *= (1+epsilon);
    }

    k_centers = complete_k_centers(graph, k_centers, k, map_complete_k_centers);
    return k_centers;
}
