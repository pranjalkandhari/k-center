#include <bits/stdc++.h>
#include "../algorithms_for_static_graphs/alpha_approximate_gonzalez.h"
#include "../algorithms_for_static_graphs/mdri.h"
#include "../utils/graph_preprocessing.h"
#include "../utils/input_output.h"
#include "../utils/graph_dynamics.h"
#include "../utils/file_handling.h"

using namespace std;

string INPUT_DATA_BASE_PATH = "../data/road_networks/";

int main() {
    vector<string> graph_files = get_list_of_txt_files(INPUT_DATA_BASE_PATH);

    for (string file: graph_files) {
        // cout<<"File: "<<file<<endl;
        string file_path = INPUT_DATA_BASE_PATH + file;
        // if (file.find("test") != string::npos) {
        //     cout<<"File is NOT a test file"<<endl;
        //     continue;
        // }
        map<int, pair<double, double> > vertex_coordinate_map;
        set<pair<int, int> > edge_list;
        // The input_graph() inputs the graph and returns it. It also populates the vertex_coordinate_map and edge_list.
        // vector<vector<pair<int, double>>> full_graph = return_test_graph();
        vector<vector<pair<int, double>>> full_graph = input_graph(file_path, vertex_coordinate_map);
        // Making the graph "sequenceable" below. That is adding nodes from 0 to V-1 (in order) all the intermediate graphs remain connected.
        map<int, int> old_to_new_index;
        full_graph = generate_sequenceable_graph(full_graph, old_to_new_index);
        // The sequenceable graph is formed. It is a random graph that satifies the "sequenceable" property mentioned above.
        // print_graph(full_graph);
        
        std::random_device rd;  // Seed generator
        std::mt19937 gen(rd()); // Mersenne Twister engine
        std::uniform_int_distribution<> dist(1, full_graph.size()); // Range [1, V]

        int number_of_test_case = 100;
        for (int test_number = 1; test_number<=number_of_test_case; test_number++) {
            int target_size = dist(gen);
            cout<<"target_size: "<<target_size<<endl;
            cout<<"full_graph.size(): "<<full_graph.size()<<endl;
            vector<vector<pair<int, double>>> graph_incremental;
            incremental_update(graph_incremental, full_graph, target_size);

            vector<vector<pair<int, double>>> graph_decremental = full_graph;
            decremental_update(graph_decremental, full_graph, full_graph.size()-target_size);
            
            if (!are_graphs_equal(graph_incremental, graph_decremental)) {
                cout<<"Graphs are NOT equal"<<endl;
            } else {
                cout<<"Graphs are equal"<<endl;
                
                if (!is_graph_valid(graph_incremental)) {
                    cout<<"Graph is NOT valid"<<endl;
                } else {
                    cout<<"Graph is valid"<<endl;
                }

                if (!is_graph_connected(graph_incremental)) {
                    cout<<"Graph is NOT connected"<<endl;
                } else {
                    cout<<"Graph is connected"<<endl;
                }
            }

            cout<<"---------------"<<endl;
        }
        break;
    }
}
