#include <bits/stdc++.h>
using namespace std;

vector<vector<pair<int, double>>> generate_sequenceable_graph(vector<vector<pair<int, double>>> &graph) {
    int V = graph.size();
    if (V == 0) {
        // Empty graph:
        return graph;
    }
    
    random_device rd;           // seed source (non-deterministic)
    mt19937 gen(rd());          // Mersenne Twister RNG
    uniform_int_distribution<> dis(0, V - 1);

    int new_node_index = 0;
    map<int, int> old_to_new_index;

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
