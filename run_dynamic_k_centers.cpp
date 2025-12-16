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
#include "algorithms_for_dynamic_graphs/fully_dynamic.h"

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
    "fully_dynamic"
};

vector<int> K_VALUE_LIST = {5};

double EPSILON_K_BOUNDED_2_2_RULING = 0.1;

double EPSILON_DYNAMIC_MDRI = 0.1;

int main() {
    vector<string> graph_files = get_list_of_txt_files(INPUT_DATA_BASE_PATH);

    set<string> set_of_completed_instances = create_set_of_completed_instances(OUTPUT_CSV_FILE); // Format: file_name + algorithm + k_string + dynamic_setting_type + step_string

    bool is_empty = !fs::exists(OUTPUT_CSV_FILE) || fs::file_size(OUTPUT_CSV_FILE) == 0;

    ofstream csv(OUTPUT_CSV_FILE, ios::app);
    if (is_empty) {
        csv << "file,algorithm,k,dynamic_setting,size,k_centers\n";
    }

    for (string file: graph_files) {
        // cout<<"File: "<<file<<endl;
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

        map<double, K_BOUNDED_2_2_DATA> map_k_bounded_2_2_data;

        map<double, Decremental_algorithm_data> r_data_map;
        
        // Map to data data for dynamic mdri algorithm
        map<double, set<int>> r_mdri_map;

        vector<vector<pair<int, double>>> graph;
    
        
        // We also need to update the vertex_coordinate_map for our new map.
        remap_vertex_coordinate_map(vertex_coordinate_map, old_to_new_index);
        // map_complete_k_centers: incomplete k_centers -> completer_k_centers
        map<set<int>, set<int>> map_complete_k_centers_for_decremental;

        save_graph_with_coordinates_in_file(full_graph, SEQUENCEABLE_GRAPH_FOLDER+file, vertex_coordinate_map);

        // The sequenceable graph is formed. It is a random graph that satifies the "sequenceable" property mentioned above.
        // print_graph(full_graph);

        
        
        
        
        for (int k: K_VALUE_LIST) {

            // cout<<"graph: "<<graph.size()<<endl;

            // graph_for_2_2_ruling is a seperate graph for 2,2 ruling set algorithm: has all the nodes in the start but no edges
            vector<vector<pair<int, double>>> graph_for_2_2_ruling(full_graph.size(), vector<pair<int, double>>());
            set<int> valid_nodes_for_k_bounded_2_2;
            set<pair<int, int>> k_bounded_2_2_edge_list;
            for (string dynamic_setting: DYNAMIC_SETTING_LIST) {
                for (int update_number=1; update_number<=full_graph.size(); update_number++) {
                    if (dynamic_setting == "incremental_setting") {
                        incremental_update(graph, full_graph);
                    } else if (dynamic_setting == "decremental_setting") {
                        decremental_update(graph, full_graph);
                    }
                    string size_string = to_string(graph.size());
                    
                    string k_string = to_string(k);
                    for (string algorithm: ALGORITHM_LIST) {
                        string instance = file + algorithm + k_string + dynamic_setting + size_string;

                        // cout<<"--"<<endl;
                        // cout<<(set_of_completed_instances.find(instance) != set_of_completed_instances.end())<<endl;
                        // cout<<is_graph_valid(graph) <<endl;
                        // cout<<"--"<<endl;
                        
                        // Continue if: instance is already done, graph is invalid, or size of graph < k:
                        // cout<<"instance: "<<instance<<endl;
                        if (set_of_completed_instances.find(instance) != set_of_completed_instances.end()) {
                            continue;
                        }

                        // cout<<"algorithm: "<<algorithm<<endl;
                        // cout<<"dynamic setting:"<<dynamic_setting<<endl;

                        set<int> k_centers;

                        if (algorithm == "alpha_approximate_gonzalez_algorithm" && graph.size() <= k && is_graph_valid(graph)) {
                            k_centers = alpha_approximate_gonzalez_algorithm(graph, k);
                            write_csv_row(csv, file, algorithm, k_string, dynamic_setting, size_string, k_centers);
                        } 
                        
                        else if (algorithm == "mdri" && graph.size() <= k && is_graph_valid(graph)) {
                            k_centers = k_centers_using_mdri(graph, k);
                            write_csv_row(csv, file, algorithm, k_string, dynamic_setting, size_string, k_centers);
                        } 
                        
                        else if (dynamic_setting == "incremental_setting" && algorithm == "k_bounded_2_2_ruling"
                        && valid_nodes_for_k_bounded_2_2.size() < full_graph.size()-1) {
                            cout<<"Call graph for k_bounded_2_2_ruling: "<<endl;
                            int new_node = valid_nodes_for_k_bounded_2_2.size();
                            
                            cout<<"new_node: "<<new_node<<endl;
                            
                            k_centers = k_bounded_2_2_ruling_insert_node(full_graph, graph_for_2_2_ruling, k, new_node, 
                            map_k_bounded_2_2_data, EPSILON_K_BOUNDED_2_2_RULING , valid_nodes_for_k_bounded_2_2, k_bounded_2_2_edge_list);

                            string size_string_2_2_ruling = to_string(valid_nodes_for_k_bounded_2_2.size());
                            write_csv_row(csv, file, algorithm, k_string, dynamic_setting, size_string_2_2_ruling, k_centers);
                            cout<<"============================================================"<<endl;

                        } else if (dynamic_setting == "incremental_setting" && algorithm == "dynamic_mdri" && is_graph_valid(graph)) {
                            k_centers = dynamic_mdri_k_centers_with_new_node(graph, k, EPSILON_DYNAMIC_MDRI, r_mdri_map);
                            write_csv_row(csv, file, algorithm, k_string, dynamic_setting, size_string, k_centers);
                            // cout<<"============================================================"<<endl;
                        } else if (dynamic_setting == "decremental_setting" && algorithm == "decremental_algorithm" && is_graph_valid(graph)) {
                            k_centers = decremental_k_centers_after_deleted_node(full_graph, graph, k, EPSILON_DYNAMIC_MDRI, r_data_map,
                            map_complete_k_centers_for_decremental);
                            write_csv_row(csv, file, algorithm, k_string, dynamic_setting, size_string, k_centers);
                        } else if(algorithm == "fully_dynamic" && is_graph_valid(graph)) {
                            k_centers = find_k_centers_on_update(graph, k);
                            write_csv_row(csv, file, algorithm, k_string, dynamic_setting, size_string, k_centers);
                        }

                        

                        // cout<<"k centers size: "<<k_centers.size()<<endl;
                        // for (int center: k_centers) {
                        //     cout<<center<<" ";
                        // }
                        // cout<<endl;
                    }
                    if (update_number > 100) {
                        // break;
                    }
                }
            }
        }       
        // cout<<"============="<<endl;
    }
}
