#include <bits/stdc++.h>

using namespace std;

void incremental_update(vector<vector<pair<int, double>>> &graph, vector<vector<pair<int, double>>> &full_graph, int number_of_updates = 1) {

    for (int update_number = 1; update_number<=number_of_updates; update_number++) {
        if (graph.size() >= full_graph.size()) {
            cout<<"Returning incremental_update | Graph is already full"<<endl;
            return;
        }
        int node_to_add = graph.size();
        graph.push_back(vector<pair<int, double>>());
        // We add node_to_add to out graph from the full_graph.
        // Only those edges are added whos both ends are in the graph (including node_to_add).

        // Iterate in full_graph to add edges:
        vector<pair<int, double>> edge_list_from_node_to_add = full_graph[node_to_add];
        for (pair<int, double> edge_from_node_to_add: edge_list_from_node_to_add) {
            // Add this edge if the other end of the edge is in the graph (other_end <= graph.size())
            if (edge_from_node_to_add.first < graph.size()) {
                int a = node_to_add;
                int b = edge_from_node_to_add.first;
                double w = edge_from_node_to_add.second;
                
                // Add edge to graph:
                graph[a].push_back(make_pair(b, w));
                graph[b].push_back(make_pair(a, w));
            }
        }
    }
}


void decremental_update(vector<vector<pair<int, double>>> &graph, vector<vector<pair<int, double>>> &full_graph, int number_of_updates = 1) {
    for (int update_number = 1; update_number<=number_of_updates; update_number++) {
        if (graph.size() == 0) {
            cout<<"Returning decremental_update | Graph is already empty"<<endl;
            return;
        }

        int node_to_remove = graph.size()-1; // Last node
        // Remove all it's edges from it's neighbours:
        for (int i=0; i<graph[node_to_remove].size(); i++) {
            int a = graph[node_to_remove][i].first;
            auto it = find(graph[a].begin(), graph[a].end(), make_pair(node_to_remove, graph[node_to_remove][i].second));
            if (it != graph[a].end()) {
                graph[a].erase(it);
            }
        }

        // Removing node_to_remove:
        graph.pop_back();
    }
}
