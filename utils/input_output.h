#include <bits/stdc++.h>
#include "distance_functions.h"

namespace fs = std::filesystem;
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


vector<vector<pair<int, double>>> input_graph(string file_path, map<int, pair<double, double> > &vertex_coordinate_map) {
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


void save_graph_with_coordinates_in_file (vector<vector<pair<int, double>>> graph, string output_file_path, map<int, pair<double, double> > vertex_coordinate_map) {
    const int V = static_cast<int>(graph.size());

    // Collect unique undirected edges (write only when u < v)
    struct Edge { int u, v; double w; };
    vector<Edge> edges;
    edges.reserve(V * 2);

    for (int u = 0; u < V; ++u) {
        for (const auto& e : graph[u]) {
            int v = e.first;
            double w = e.second;
            if (v < 0 || v >= V) {
                throw std::runtime_error("Invalid edge endpoint: " + to_string(u) + " -> " + to_string(v));
            }
            if (u < v) {                 // write each undirected edge once
                edges.push_back({u, v, w});
            }
        }
    }

    ofstream out(output_file_path);
    if (!out) throw runtime_error("Failed to open output file: " + output_file_path);

    // Header
    out << V << "\n";
    out << edges.size() << "\n";

    // Edges: u v w
    out << setprecision(17); // preserve double precision
    for (const auto& e : edges) {
        out << e.u << " " << e.v << " " << e.w << "\n";
    }

    // Now our graph is saved, we need to save the coordinates
    for (int v=0; v<graph.size(); v++) {
        if (vertex_coordinate_map.find(v) == vertex_coordinate_map.end()) {
            cout<<"Vertex "<<v<<" does not exist in the vertex_coordinate_map"<<endl;
        } else {
            out<<v<<" "<<vertex_coordinate_map[v].first<<" "<<vertex_coordinate_map[v].second<<"\n";
        }
    }
}
