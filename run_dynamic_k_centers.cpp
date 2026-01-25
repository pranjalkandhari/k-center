#include <bits/stdc++.h>
#include "algorithms_for_static_graphs/alpha_approximate_gonzalez.h"
#include "algorithms_for_static_graphs/mdri.h"
#include "utils/graph_preprocessing.h"
#include "utils/input_output.h"
#include "utils/graph_dynamics.h"
#include "utils/file_handling.h"
#include "algorithms_for_dynamic_graphs/k_bounded_2_2_ruling.h"
#include "algorithms_for_dynamic_graphs/dynamic_mdri.h"
#include "algorithms_for_dynamic_graphs/decremental_algorithm.h"
#include "algorithms_for_dynamic_graphs/decremental_2_approx.h"
#include "algorithms_for_dynamic_graphs/fully_dynamic.h"
#include "algorithms_for_dynamic_graphs/dynamic_alpha_gon.h"
#include "utils/metrics_functions.h"

using namespace std;

vector<string> DYNAMIC_SETTING_LIST = {"incremental_setting",
    "decremental_setting"
    }; // DO NOT change the order in the list as decremental graph need full grpah to start with.

string INPUT_DATA_BASE_PATH = "data/road_networks/";
string OUTPUT_CSV_FILE = "output.csv";

string SEQUENCEABLE_GRAPH_FOLDER = "data/road_networks/sequenceable_graphs/";

vector<string> ALGORITHM_LIST = {
    // "alpha_approximate_gonzalez_algorithm",
    // "mdri",
    // "k_bounded_2_2_ruling",
    // "dynamic_mdri",
    // "decremental_algorithm",
    // "fully_dynamic",
    // "fully_dynamic_bfs",
    // "dynamic_alpha_gon",
    // "decremental_2_approx",
};

vector<int> K_VALUE_LIST = {5, 10, 15, 20, 25, 30};

double EPSILON_K_BOUNDED_2_2_RULING = 0.1;

double EPSILON_DYNAMIC_MDRI = 0.1;

double EPSILON_DECREMENTAL = 0.1;

int NUMBER_OF_RANDOM_RUNS = 2;

double total_global_time = 0;
double total_max_distance = 0;

int main() {
    vector<string> graph_files = get_list_of_txt_files(INPUT_DATA_BASE_PATH);

    set<string> set_of_completed_instances = create_set_of_completed_instances(OUTPUT_CSV_FILE); // Format: file_name + algorithm + k_string + dynamic_setting_type + step_string

    bool is_empty = !fs::exists(OUTPUT_CSV_FILE) || fs::file_size(OUTPUT_CSV_FILE) == 0;

    ofstream csv(OUTPUT_CSV_FILE, ios::app);
    if (is_empty) {
        csv << "filename,algorithm,k,dynamic_setting,size,random_run_id,time_ms,max_dist,max_dist_node,avg_dist,k_centers\n";
    }
    for (string file: graph_files) {
        for (int random_run_id = 1; random_run_id <= NUMBER_OF_RANDOM_RUNS; random_run_id++) {
        
            cout<<"file: "<<file<<endl;
            cout<<"random_run_id: "<<random_run_id<<endl;
            string file_path = INPUT_DATA_BASE_PATH + file;
            // if (file.find("test") != string::npos) {
            //     cout<<"File is NOT a test file"<<endl;
            //     continue;
            // }
            
            // The input_graph() inputs the graph and returns it. It also populates the vertex_coordinate_map.
            // vector<vector<pair<int, double>>> full_graph = return_test_graph();
            map<int, pair<double, double> > vertex_coordinate_map;
            vector<vector<pair<int, double>>> full_graph = input_graph(file_path, vertex_coordinate_map);

            // Making the graph "sequenceable" below. That is adding nodes from 0 to V-1 (in order) all the intermediate graphs remain connected.
            // Also, the function generate_sequenceable_graph populates old_to_new_index map. The is a maping of old to new node indices.
            map<int, int> old_to_new_index;
            full_graph = generate_sequenceable_graph(full_graph, old_to_new_index);

            double min_weight = numeric_limits<double>::infinity();
            double max_weight = 0;

            for (int node = 0; node<full_graph.size(); node++) {
                for (pair<int, double> neighbour_weight: full_graph[node]) {
                    
                    double weight = neighbour_weight.second;
                    if (weight < min_weight) {
                        min_weight = weight;
                    }

                    if (weight > max_weight) {
                        max_weight = weight;
                    }
                }
            }
            double min_r = min_weight;
            double max_r = full_graph.size()*max_weight;

            save_graph_with_coordinates_in_file(full_graph, SEQUENCEABLE_GRAPH_FOLDER+file, vertex_coordinate_map);

            // The sequenceable graph is formed. It is a random graph that satifies the "sequenceable" property mentioned above.
            // print_graph(full_graph);

            for (int k: K_VALUE_LIST) {

                map<double, K_BOUNDED_2_2_DATA> map_k_bounded_2_2_data;

                map<double, Decremental_algorithm_data> r_data_map;

                map<double, Decremental_two_approx_data> r_data_map_2_approx;
                
                // Map to data data for dynamic mdri algorithm
                map<double, set<int>> r_mdri_map;

                vector<vector<pair<int, double>>> graph;
            
                
                // We also need to update the vertex_coordinate_map for our new map.
                remap_vertex_coordinate_map(vertex_coordinate_map, old_to_new_index);
                // map_complete_k_centers: incomplete k_centers -> completer_k_centers
                map<set<int>, set<int>> map_complete_k_centers_for_decremental;

                // cout<<"graph: "<<graph.size()<<endl;

                // graph_for_2_2_ruling is a seperate graph for 2,2 ruling set algorithm: has all the nodes in the start but no edges
                vector<vector<pair<int, double>>> graph_for_2_2_ruling(full_graph.size(), vector<pair<int, double>>());
                set<int> valid_nodes_for_k_bounded_2_2;
                set<pair<int, int>> k_bounded_2_2_edge_list;
                
                for (string algorithm: ALGORITHM_LIST) {
                    for (string dynamic_setting: DYNAMIC_SETTING_LIST) {

                        DATA_DYNAMIC_ALPHA_GON data_dynamic_alpha_gon(full_graph.size());

                        for (int update_number=1; update_number<=full_graph.size(); update_number++) {
                            
                            if (dynamic_setting == "incremental_setting") {
                                if (update_number == 1) {
                                    graph.clear();
                                }
                                incremental_update(graph, full_graph);
                            } else if (dynamic_setting == "decremental_setting") {
                                if (update_number == 1) {
                                    graph = full_graph;
                                }
                                decremental_update(graph, full_graph);
                            }
                            string size_string = to_string(graph.size());
                            
                            string k_string = to_string(k);
                            
                            string instance = file + algorithm + k_string + dynamic_setting + size_string;

                            if (set_of_completed_instances.find(instance) != set_of_completed_instances.end()) {
                                continue;
                            }

                            set<int> k_centers;

                            // cout<<"Algorithm: "<<algorithm<<endl;
                            bool discard_writing_row = true;

                            auto start_time = std::chrono::high_resolution_clock::now();
                            if (algorithm == "alpha_approximate_gonzalez_algorithm" && graph.size() > k && is_graph_valid(graph)) {
                                // cout<<"Call alpha_approximate_gonzalez_algorithm"<<endl;
                                // cout<<"graph.size(): "<<graph.size()<<endl;
                                k_centers = alpha_approximate_gonzalez_algorithm(graph, k);
                                discard_writing_row = false;
                            } 
                            
                            else if (algorithm == "mdri" && graph.size() > k && is_graph_valid(graph)) {
                                k_centers = k_centers_using_mdri(graph, k);
                                discard_writing_row = false;
                            } 
                            
                            else if (dynamic_setting == "incremental_setting" && algorithm == "k_bounded_2_2_ruling"
                            && valid_nodes_for_k_bounded_2_2.size() < full_graph.size()-1) {
                                // k-bounded (2,2)-ruling is skipped for now 
                                
                                // cout<<"Call graph for k_bounded_2_2_ruling: "<<endl;
                                // int new_node = valid_nodes_for_k_bounded_2_2.size();
                                
                                // cout<<"new_node: "<<new_node<<endl;
                                
                                // k_centers = k_bounded_2_2_ruling_insert_node(full_graph, graph_for_2_2_ruling, k, new_node, 
                                // map_k_bounded_2_2_data, EPSILON_K_BOUNDED_2_2_RULING , valid_nodes_for_k_bounded_2_2, k_bounded_2_2_edge_list);

                                // string size_string_2_2_ruling = to_string(valid_nodes_for_k_bounded_2_2.size());
                                // write_csv_row(csv, file, algorithm, k_string, dynamic_setting, size_string_2_2_ruling, k_centers);
                                // cout<<"============================================================"<<endl;
                                // discard_writing_row = false;
                            }
                            
                            else if (dynamic_setting == "incremental_setting" && algorithm == "dynamic_mdri" && is_graph_valid(graph)) {
                                k_centers = dynamic_mdri_k_centers_with_new_node(graph, k, EPSILON_DYNAMIC_MDRI, r_mdri_map, min_r, max_r/sqrt(k));
                                discard_writing_row = false;
                            } 
                            
                            else if (dynamic_setting == "decremental_setting" && algorithm == "decremental_algorithm" && is_graph_valid(graph)) {
                                k_centers = decremental_k_centers_after_deleted_node(full_graph, graph, k, EPSILON_DECREMENTAL, r_data_map,
                                map_complete_k_centers_for_decremental, min_r, max_r/sqrt(k));
                                discard_writing_row = false;
                            } 
                            
                            else if(algorithm == "fully_dynamic" && is_graph_valid(graph)) {
                                k_centers = find_k_centers_on_update(graph, k);
                                discard_writing_row = false;
                            }

                            else if(algorithm == "fully_dynamic_bfs" && is_graph_valid(graph)) {
                                k_centers = find_k_centers_on_update(graph, k, true);
                                discard_writing_row = false;
                            }

                            else if (dynamic_setting == "incremental_setting" && algorithm == "dynamic_alpha_gon" && is_graph_valid(graph)) {
                                data_dynamic_alpha_gon.incremental_update(graph, k);
                                k_centers = data_dynamic_alpha_gon.k_centers;
                                discard_writing_row = false;
                            }

                            else if (dynamic_setting == "decremental_setting" && algorithm == "dynamic_alpha_gon" && is_graph_valid(graph)) {
                                data_dynamic_alpha_gon.decremental_update(graph, k);
                                k_centers = data_dynamic_alpha_gon.k_centers;
                                discard_writing_row = false;
                            } 

                            else if (dynamic_setting == "decremental_setting" && algorithm == "decremental_2_approx" && is_graph_valid(graph)) {
                                k_centers = decremental_2_approx_after_deleted_node(full_graph, graph, k, EPSILON_DECREMENTAL, r_data_map_2_approx,
                                map_complete_k_centers_for_decremental, min_r, max_r/sqrt(k));
                                discard_writing_row = false;
                            }

                            auto end_time = std::chrono::high_resolution_clock::now();
                            double time_in_ms = std::chrono::duration<double, std::milli>(end_time - start_time).count();

                            vector<double> distances(graph.size(), numeric_limits<double>::infinity());
                            pair<double, int> max_distance_and_node = find_maximum_distance_and_node(graph, k_centers, distances, true);
                            double average_distance = find_average_distance(graph, k_centers, distances);

                            total_global_time += time_in_ms;
                            total_max_distance += max_distance_and_node.first;

                            write_csv_row(csv, file, algorithm, k_string, dynamic_setting, size_string, k_centers, random_run_id, time_in_ms, 
                                max_distance_and_node.first, max_distance_and_node.second, average_distance, discard_writing_row);
                            
                        }
                    }
                }
            }
        }
    }
    cout<<"total_global_time: "<<total_global_time<<endl;
    cout<<"total_max_distance: "<<total_max_distance<<endl;
}
