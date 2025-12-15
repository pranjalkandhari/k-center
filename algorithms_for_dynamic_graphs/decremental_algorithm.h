// The terminology in this file is taken from the paper:
// Dynamic algorithms for k-center on graphs [Cruciani Et al.]. Page: 19, 30
#include <bits/stdc++.h>
#include "../algorithms_for_static_graphs/common_functions.h"
#include "common_functions.h"
#include "utils.h"
using namespace std;

struct Decremental_algorithm_data {
    set<int> MIS;
    Decremental_algorithm_data(vector<vector<pair<int, double>>> &full_graph, double r_approx, int k) {
        // graph is subject to edge deletions
        // A full graph is expected here
        MIS = k_valid_static_2_1_ruling(full_graph, r_approx, k);
        print_first_n_and_size(MIS, 10);
    }

    void update_MIS(vector<vector<pair<int, double>>> &graph) {
        
    }
};

set<int> decremental_k_centers_after_deleted_node(vector<vector<pair<int, double>>> &full_graph,
    vector<vector<pair<int, double>>> &graph, int k, double epsilon, 
    map<double, Decremental_algorithm_data> &r_data_map) {
    // cout<<"decremental_k_centers_after_deleted_node"<<endl;
    // print_first_10_nodes(graph);
    int deleted_node = graph.size();
    
    set<int> k_centers;
    double r = 1.0;
    
    int max_valid_size = 0;

    for (int i=0; i<100; i++) {
        
        auto it = r_data_map.find(r);
        if (it == r_data_map.end()) {
            it = r_data_map.try_emplace(r, full_graph, r, k).first;
        }
        Decremental_algorithm_data& decremental_algorithm_data = it->second;

        decremental_algorithm_data.MIS.erase(deleted_node);
        // We dont need updates as we take the maximum size <= k. So if size is not maximum we will not choose that r.

        if (decremental_algorithm_data.MIS.size() <=k && decremental_algorithm_data.MIS.size() > max_valid_size) {
            k_centers = decremental_algorithm_data.MIS;
            max_valid_size = decremental_algorithm_data.MIS.size();
        }
        r *= (1+epsilon);
    }
    return k_centers;
}