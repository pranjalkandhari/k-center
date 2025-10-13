#include <bits/stdc++.h>
#include "json.hpp"
#include "distance_functions.h"

namespace fs = std::filesystem;
using json = nlohmann::json;
using namespace std;

vector<string> get_list_of_txt_files(string path) {
    // Inputing graph file:
    vector<string> graph_files;
    try {
        for (const auto &entry : fs::directory_iterator(path)) {
            if (entry.is_regular_file() && entry.path().extension() == ".txt") {
                graph_files.push_back(entry.path().filename().string());
            }
        }
        sort(graph_files.begin(), graph_files.end()); // Sorting file names alphabetically.
        // cout << "Sorted .txt files:\n"; // Printing sorted file names.
        // for (const auto &file : graph_files) {
        //     cout << file << endl;
        // }
        // cout<<"------------"<<endl;
    } catch (const fs::filesystem_error &e) {
        cerr << "Error: " << e.what() << endl;
    }
    return graph_files;
}


json initialize_json(string OUTPUT_DATA) {
    json output_json;
    ifstream cin_json(OUTPUT_DATA);
    if (cin_json.good()) {
        try {
            cin_json>>output_json; // Valid file exsits.
        } catch (...) {
            output_json = json::object(); // Problem in parsing: Start fresh.
        }
    } else {
        output_json = json::object(); // File doesn’t exist
    }
    return output_json;
}


void save_json(json output_json, string OUTPUT_DATA_FILE) {
    ofstream cout_json(OUTPUT_DATA_FILE);
    cout_json << output_json.dump(4);
}

vector<vector<pair<int, double>>> input_graph(string file_path, map<int, pair<double, double> > &vertex_coordinate_map, set<pair<int, int> > &edge_list) {
    freopen(file_path.c_str(), "r", stdin);
    int V,E;
    cin>>V>>E;

    // Inputing the vertices with their coordinates
    for (int i=0; i<V; i++) {
        int id;
        double latitude, longitude;
        cin>>id>>latitude>>longitude;
        vertex_coordinate_map[id] = make_pair(latitude, longitude);
    }

    // Inputing the edges:
    vector<vector<pair<int,double> > > graph(V, vector<pair<int,double> >());
    for (int i=0; i<E; i++) {
        int a,b;
        cin>>a>>b;

        double lat1 = vertex_coordinate_map[a].first;
        double lon1 = vertex_coordinate_map[a].second;
        double lat2 = vertex_coordinate_map[b].first;
        double lon2 = vertex_coordinate_map[b].second;

        // Weight is the Euclidean distance between 2 points.
        double weight = haversine(lat1, lon1, lat2, lon2); // Distance in kilometers.
        weight *= 1000;
        
        graph[a].push_back(make_pair(b, weight));
        graph[b].push_back(make_pair(a, weight));
        
        // Ordering a and b and adding edge to the edge list:
        if (a > b) {
            int temp = a;
            a = b;
            b = temp;
        }
        edge_list.insert(make_pair(a,b));
    }
    return graph;
}

void print_graph(const vector<vector<pair<int, double>>>& graph, int n = 10) {
    cout << "Graph contents (first " << n << " nodes):\n";

    int limit = min(n, (int)graph.size());
    for (int u = 0; u < limit; ++u) {
        cout << u << ": ";
        for (const auto& [v, w] : graph[u]) {
            cout << "(" << v << ", " << w << ") ";
        }
        cout << "\n";
    }

    if (graph.size() > n) {
        cout << "... (" << graph.size() - n << " more nodes not shown)\n";
    }
}



vector<vector<pair<int, double>>> return_test_graph() {
    // Hardcoded graph data
    string graph_data1 = R"(
        8
        9
        0 2 10
        2 4 20
        2 6 30
        4 6 40
        6 7 50
        3 7 60
        3 5 70
        5 7 80
        1 5 90
    )";

    stringstream ss(graph_data1);
    
    int V, E;
    ss >> V >> E;

    vector<vector<pair<int, double>>> graph(V);

    for (int i = 0; i < E; ++i) {
        int u, v;
        double w;
        ss >> u >> v >> w;
        graph[u].push_back({v, w});
        graph[v].push_back({u, w}); // undirected
    }

    return graph;
}
