#include <bits/stdc++.h>
#include "algorithms_for_static_graphs/alpha_approximate_gonzalez.h"
#include "algorithms_for_static_graphs/mdri.h"
#include "utils/json.hpp"
#include "utils/graph_preprocessing.h"
#include "utils/input_output.h"
#include "utils/graph_dynamics.h"
#include "utils/file_handling.h"

using namespace std;
using json = nlohmann::json;

string INCREMENTAL_SETTING = "incremental_setting";
string DECREMENTAL_SETTING = "decremental_setting";
string DYNAMIC_SETTING = INCREMENTAL_SETTING;

string INPUT_DATA_BASE_PATH = "data/road_networks/";
string OUTPUT_DATA_FILE = "output_data.json";

vector<string> ALGORITHM_LIST = {
    "alpha_approximate_gonzalez_algorithm",
};
vector<int> K_VALUE_LIST = {5, 10, 100, 200};

int main() {
    vector<string> graph_files = get_list_of_txt_files(INPUT_DATA_BASE_PATH);

    json output_json = initialize_json(OUTPUT_DATA_FILE);

    ofstream csv("output.csv");
    csv << "file,algorithm,k_string,incremental_setting,step_string,k_centers\n";



    // Inputing graphs:
    for (string file: graph_files) {
        cout<<"File: "<<file<<endl;
        string file_path = INPUT_DATA_BASE_PATH + file;
        // if (file.find("test") != string::npos) {
        //     cout<<"File is NOT a test file"<<endl;
        //     continue;
        // }
        map<int, pair<double, double> > vertex_coordinate_map;
        set<pair<int, int> > edge_list;
        // The input_graph() inputs the graph and returns it. It also populates the vertex_coordinate_map and edge_list.
        // vector<vector<pair<int, double>>> full_graph = return_test_graph();
        vector<vector<pair<int, double>>> full_graph = input_graph(file_path, vertex_coordinate_map, edge_list);
        // Making the graph "sequenceable" below. That is adding nodes from 0 to V-1 (in order) all the intermediate graphs remain connected.
        full_graph = generate_sequenceable_graph(full_graph);
        // The sequenceable graph is formed. It is a random graph that satifies the "sequenceable" property mentioned above.
        // print_graph(full_graph);

        for (string algorithm: ALGORITHM_LIST) {
            for (int k: K_VALUE_LIST) {
                vector<vector<pair<int, double>>> graph;
                // Incremenatal setting updates: We add edges to the empty graph till it becomes full
                for (int update_number=1; update_number<=full_graph.size(); update_number++) {
                    incremental_update(graph, full_graph);
                    // We need to find k centers here
                    if (!is_graph_valid(graph)) {
                        cout<<"graph is NOT VALID"<<endl;
                        continue;
                    }
                    cout<<"graph size: "<<graph.size()<<endl;
                    if (graph.size() <= 10) {
                        continue;
                    }
                    set<int> k_centers = alpha_approximate_gonzalez_algorithm(graph, 10);
                    
                    string k_string = "k_" + to_string(k);
                    string step_string = "step_" + to_string(update_number);
                    output_json[file][algorithm][k_string][INCREMENTAL_SETTING][step_string] = k_centers;

                    write_csv_row(csv, file, algorithm, k_string, INCREMENTAL_SETTING, step_string, k_centers);
                    
                    // k_centers = k_centers_using_mdri(graph, 10);
                    cout<<"k centers size: "<<k_centers.size()<<endl;
                    for (int center: k_centers) {
                        cout<<center<<" ";
                    }
                    cout<<endl;
                }
                if (are_graphs_equal(graph, full_graph)) {
                    cout<<"graph is equal to the full_graph"<<endl;
                }

                // Decremental setting updates: Now we can reduce the graph from full to empty by removing edges:
                for (int update_number=1; update_number<=full_graph.size(); update_number++) {
                    decremental_update(graph, full_graph);
                    if (!is_graph_valid(graph)) {
                        cout<<"graph is NOT VALID"<<endl;
                        continue;
                    }
                }
                if (graph.size() == 0) {
                    cout<<"graph is empty"<<endl;
                }
            }
        }        
        cout<<"============="<<endl;
        break;
    }
    save_json(output_json, OUTPUT_DATA_FILE);
}
