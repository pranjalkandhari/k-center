// The terminology in this file is taken from the paper:
// Dynamic algorithms for k-center on graphs [Cruciani Et al.]. Page: 19, 30
#pragma once
#include <bits/stdc++.h>
#include "../algorithms_for_static_graphs/common_functions.h"
#include "../algorithms_for_static_graphs/mdri.h"
#include "common_functions.h"
#include "utils.h"
using namespace std;

struct Decremental_algorithm_data {
    set<int> distance_r_ind_set;
    double r;
    Decremental_algorithm_data(vector<vector<pair<int, double>>> &full_graph, double r_approx, int k) {
        distance_r_ind_set = find_maximal_distance_r_independent_set(full_graph, r_approx, false);
        r = r_approx;
    }
};

set<int> complete_k_centers(vector<vector<pair<int, double>>> &graph, 
    set<int> &incomplete_k_centers, int k, map<set<int>, set<int>> &map_complete_k_centers);

set<int> decremental_k_centers_after_deleted_node(vector<vector<pair<int, double>>> &full_graph,
    vector<vector<pair<int, double>>> &graph, int k, double epsilon, 
    map<double, Decremental_algorithm_data> &r_data_map, 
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
        Decremental_algorithm_data& decremental_algorithm_data = it->second;

        decremental_algorithm_data.distance_r_ind_set.erase(deleted_node);
        // We dont need updates as we take the maximum size <= k. So if size is not maximum we will not choose that r.

        if (decremental_algorithm_data.distance_r_ind_set.size() <= k && decremental_algorithm_data.distance_r_ind_set.size() > max_valid_size) {
            k_centers = decremental_algorithm_data.distance_r_ind_set;
            max_valid_size = decremental_algorithm_data.distance_r_ind_set.size();
        }
        r *= (1+epsilon);
    }

    k_centers = complete_k_centers(graph, k_centers, k, map_complete_k_centers);
    return k_centers;
}


// Take incomplete k_centers and returns compelete k_centers
set<int> complete_k_centers(vector<vector<pair<int, double>>> &graph, 
    set<int> &incomplete_k_centers, int k, map<set<int>, set<int>> &map_complete_k_centers) {
    if (incomplete_k_centers.size() >= k) {
        return incomplete_k_centers; // It is not incomplete
    }


    if (map_complete_k_centers.find(incomplete_k_centers) != map_complete_k_centers.end()) {
        set<int> k_centers = incomplete_k_centers;
        for (int node: map_complete_k_centers[incomplete_k_centers]) {
            k_centers.insert(node);
        }
        return k_centers;
    }

    int count_to_add = k - incomplete_k_centers.size();
    set<int> nodes_to_add;
    vector<double> distances(graph.size(), numeric_limits<double>::infinity());
    for (int node: incomplete_k_centers) {
        dijkstra(graph, node, distances);
    }

    vector<pair<double,int>> v;
    for (int i = 0; i < distances.size(); ++i) {
        v.push_back({distances[i], i});
    }

    sort(v.rbegin(), v.rend());

    for (int i = 0; i < count_to_add && i<v.size(); ++i) {
        nodes_to_add.insert(v[i].second);
    }

    map_complete_k_centers[incomplete_k_centers] = nodes_to_add;

    set<int> k_centers = incomplete_k_centers;
    for (int node_to_add: nodes_to_add) {
        k_centers.insert(node_to_add);
    }

    return k_centers;
}
