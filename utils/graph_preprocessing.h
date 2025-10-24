#include <bits/stdc++.h>
using namespace std;

vector<vector<pair<int, double>>> generate_sequenceable_graph(vector<vector<pair<int, double>>> &graph, map<int, int> &old_to_new_index) {
    int V = graph.size();
    if (V == 0) {
        // Empty graph:
        return graph;
    }
    
    random_device rd;           // seed source (non-deterministic)
    mt19937 gen(rd());          // Mersenne Twister RNG
    uniform_int_distribution<> dis(0, V - 1);

    int new_node_index = 0;
    

    int current_node = dis(gen); // Choosing random node as starting node
    queue<int> q;
    q.push(current_node);
    set<int> visited;
    visited.insert(current_node);
    
    while(q.size() > 0) {
        current_node = q.front();
        q.pop();
        old_to_new_index[current_node] = new_node_index;
        new_node_index++;
        vector<int> neighbours;

        for (int i=0; i<graph[current_node].size(); i++) {
            int next_node = graph[current_node][i].first;
            if (visited.find(next_node) == visited.end()) {
                neighbours.push_back(next_node);
                visited.insert(next_node);
            }
        }

        // Shuffling the neighbours for randomized edge selection.
        shuffle(neighbours.begin(), neighbours.end(), gen);

        while(neighbours.size() > 0) {
            q.push(neighbours[neighbours.size()-1]);
            neighbours.pop_back();
        }
    }

    // cout<<"old_to_new_index.size(): "<<old_to_new_index.size()<<endl;
    // cout << "Contents of old_to_new_index:" << endl;
    // // for (const auto& [key, value] : old_to_new_index) {
    // //     cout << key << " -> " << value << endl;
    // // }

    // set<int> keys;
    // for (const auto& [key, value] : old_to_new_index) {
    //     keys.insert(key);
    // }

    // // Print results
    // cout << "Size of set: " << keys.size() << endl;

    // if (!keys.empty()) {
    //     cout << "Min element: " << *keys.begin() << endl;
    //     cout << "Max element: " << *keys.rbegin() << endl;
    // }

    // Now map of old to new index is ready.
    vector<vector<pair<int, double>>> sequenceable_graph(V, vector<pair<int, double>>());

    for (int node=0; node<V; node++) {
        vector<pair<int, double>> neighbours;
        for (int i=0; i<graph[node].size(); i++) {
            int next_node = graph[node][i].first;
            neighbours.push_back( make_pair(old_to_new_index[next_node], graph[node][i].second) );
        }
        sequenceable_graph[old_to_new_index[node]] = neighbours;
    }
    return sequenceable_graph;
}


bool are_graphs_equal(const vector<vector<pair<int, double>>>& g1,
                      const vector<vector<pair<int, double>>>& g2) {
    if (g1.size() != g2.size()) return false;

    int n = g1.size();
    for (int u = 0; u < n; ++u) {
        // Copy adjacency lists so we can sort
        auto adj1 = g1[u];
        auto adj2 = g2[u];

        // Sort by (neighbor, weight)
        sort(adj1.begin(), adj1.end());
        sort(adj2.begin(), adj2.end());

        if (adj1.size() != adj2.size()) return false;

        for (size_t i = 0; i < adj1.size(); ++i) {
            // Compare neighbor
            if (adj1[i].first != adj2[i].first) return false;
            // Compare weight (with small floating-point tolerance)
            if (fabs(adj1[i].second - adj2[i].second) > 1e-9) return false;
        }
    }

    return true;
}


bool is_graph_valid(const vector<vector<pair<int, double>>>& graph) {
    for (int i=0; i<graph.size(); i++) {
        for (int j=0; j<graph[i].size(); j++) {
            if (graph[i][j].first >= graph.size()) {
                return false;
            }
        }
    }
    return true;
}


bool is_graph_connected(const std::vector<std::vector<std::pair<int, double>>>& graph) {
    int n = graph.size();
    if (n == 0) return true; // empty graph considered connected

    std::vector<bool> visited(n, false);
    std::queue<int> q;

    // Find first vertex with at least one edge to start BFS
    int start = -1;
    for (int i = 0; i < n; ++i) {
        if (!graph[i].empty()) {
            start = i;
            break;
        }
    }

    if (start == -1)
        return true; // no edges at all (isolated vertices), considered connected if n <= 1

    q.push(start);
    visited[start] = true;

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        for (const auto& [v, w] : graph[u]) {
            if (!visited[v]) {
                visited[v] = true;
                q.push(v);
            }
        }
    }

    // Check if all vertices that have edges are visited
    for (int i = 0; i < n; ++i) {
        if (!graph[i].empty() && !visited[i])
            return false;
    }

    return true;
}


void remap_vertex_coordinate_map(map<int, pair<double, double> > &vertex_coordinate_map, map<int, int> &old_to_new_index) {
    map<int, pair<double, double> > new_vertex_coordinate_map;
    for (pair<int, pair<double, double>> p: vertex_coordinate_map) {
        new_vertex_coordinate_map[old_to_new_index[p.first]] = p.second;
    }
    vertex_coordinate_map = new_vertex_coordinate_map;
}
