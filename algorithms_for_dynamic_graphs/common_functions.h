#pragma once
#include <bits/stdc++.h>
using namespace std;

// dijkstra_with_updated_nodes is a variant of Dikstra's algorithm which returns the set of nodes whoes distances are updated.
// dijkstra_with_updated_nodes also considers a set of vaid nodes. If a node is not in the valid set it is not added to the queue.
set<int> dijkstra_with_updated_nodes (vector<vector<pair<int, double> > > &graph, int src, vector<double> &distances, set<int> valid_nodes) {

    if (src >= graph.size()) {
        return set<int>(); // Invalid node
    }
    
    set<int> set_A; // Set of nodes whos shortest distance has been found.

    auto cmp = [](const pair<int, double>& a, const pair<int, double>& b) {
        return a.second > b.second;
    };

    // Create a priority_queue with the lambda comparator.
    priority_queue<pair<int, double>, vector<pair<int, double>>, decltype(cmp)> set_B_pq(cmp); // Priority queue to store node, total_distance next to consider.
    
    distances[src] = 0;
    set_A.insert(src);

    // Add neighbours of source in set B (priority queue):
    for (int i=0; i<graph[src].size(); i++) {
        set_B_pq.push(graph[src][i]);
    }

    set<int> updated_nodes;

    while(set_B_pq.size() > 0) {
        // Get and remove the smallest value element in the set B priority queue:
        pair<int, double> smallest_node = set_B_pq.top();
        set_B_pq.pop();
        // Now we check if this smallest element improves our distance from src.
        if (smallest_node.second < distances[smallest_node.first]) {
            // Smallest node goes into the set A as we are sure this the smallest distance to reach it from the source.
            set_A.insert(smallest_node.first);

            distances[smallest_node.first] = smallest_node.second;

            // Adding updated node to updates set:
            updated_nodes.insert(smallest_node.first);
            
            // Now add neighbours of the smallest node to set B priority queue:
            for (int i=0; i<graph[smallest_node.first].size(); i++) {
                if ( set_A.find(graph[smallest_node.first][i].first) == set_A.end() && 
                valid_nodes.find(smallest_node.first) != valid_nodes.end()) { // Check to only add valid nodes
                    set_B_pq.push(make_pair(graph[smallest_node.first][i].first, smallest_node.second + graph[smallest_node.first][i].second));
                }
            }
        } else {
            // The smallest node is already in set A.
        }
    }

    return updated_nodes;
}


void mdri_with_T_initiated (vector<vector<pair<int, double> > > &graph, double r, vector<int> &T_list, set<int> &S,
    map<int, int> &node_to_center_map, map<int, set<int>> &center_to_nodes_map) {

    // cout<<"mdri_with_T_initiated: "<<endl;
    // cout<<"S.size: "<<S.size()<<endl;
    if (graph.size() == 0) {
        return;
    }
    vector<double> distances(graph.size(), numeric_limits<double>::max()); // Array of distances

    stack<int> T_stack;
    for (int i=0; i<T_list.size(); i++) {
        T_stack.push(T_list[i]);
    }

    while (T_stack.size() > 0) {
        int v = T_stack.top();
        T_stack.pop();
        if (distances[v] > r) {
            S.insert(v);

            // Calling Dijkstra with valid nodes:
            set<int> valid_nodes;
            for (int valid_node: T_list) {
                valid_nodes.insert(valid_node);
            }
            set<int> updated_nodes = dijkstra_with_updated_nodes(graph, v, distances, valid_nodes);
            // v is our new center. Updating both maps:
            updated_nodes.erase(v);
            center_to_nodes_map[v] = updated_nodes;
            for (int node: updated_nodes) {
                node_to_center_map[node] = v;
            }
        }
    }

}
