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

    int starting_node = dis(gen); // Choosing random node as starting node
    queue<int> q;
    q.push(starting_node);

    
    while(q.size() > 0) {
        
        int node = q.front();
        q.pop();
        old_to_new_index[starting_node] = new_node_index;
        new_node_index++;
        vector<int> neighbours;

        for (int i=0; i<graph[node].size(); i++) {
            int next_node = graph[node][i].first;
            if (old_to_new_index.find(next_node) == old_to_new_index.end()) {
                neighbours.push_back(next_node);
            }
        }

        // Shuffling the neighbours for randomized edge selection.
        shuffle(neighbours.begin(), neighbours.end(), gen);

        while(neighbours.size() > 0) {
            q.push(neighbours[neighbours.size()-1]);
            neighbours.pop_back();
        }
    }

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
