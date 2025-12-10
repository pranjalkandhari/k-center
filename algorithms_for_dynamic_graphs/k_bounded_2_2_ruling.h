// The terminology in this file is taken from the Algorithm 2 of the paper:
// Dynamic algorithms for k-center on graphs [Cruciani Et al.]. Page: 29
#include <bits/stdc++.h>
#include "../algorithms_for_static_graphs/common_functions.h"
#include "common_functions.h"
using namespace std;

struct K_BOUNDED_2_2_DATA {
    int i;
    int n;

    set<int> L;
    set<int> previous_L;

    set<int> S; // S is the approximate dominating set

    vector<vector<double>> distances_matrix;

    set<pair<int, int>> Es; // Edge set of dominating set

    bool B_initialized; // B: MIS algorithm
    set<int> MIS; // MIS to save last computed MIS

    K_BOUNDED_2_2_DATA(int V) {
        cout<<"Constructor"<<endl;
        i = 0;
        n = V;

        for (int x=0; x<V; x++) {
            L.insert(x);
        }

        distances_matrix.resize(V, vector<double>(V, -1));

        B_initialized = false;
    }
};


// find_MIS_initial is a function to find MIS 
set<int> find_MIS_initial(vector<vector<pair<int, double>>> &graph, set<pair<int, int>> &valid_edges) {
    int max_node = 0;
    for (pair<int, int> edge: valid_edges) {
        if (edge.first > max_node) {
            max_node = edge.first;
        }
    }
    vector<int> order(max_node + 1);

    // Fill with 0,1,2,...,max_node
    std::iota(order.begin(), order.end(), 0);

    // Shuffle
    static std::random_device rd;
    static std::mt19937 rng(rd());
    std::shuffle(order.begin(), order.end(), rng);

    set<int> MIS;
    for (int node: order) {
        bool to_add = true;
        for (int i=0; i<graph[node].size(); i++) {
            if (MIS.find(graph[node][i].first) != MIS.end()) {
                to_add = false;
                break;
            }
        }
        if (to_add) {
            MIS.insert(node);
        }
    }
    return MIS;
}

void update_MIS_single_edge(vector<vector<pair<int, double>>> &graph, K_BOUNDED_2_2_DATA &k_bounded_2_2_data, int u, int v) {

}


// sample_set: Chooses all elements of the initial_set with given probability
set<int> sample_set(std::set<int> initial_set, double probability) {
    set<int> sampled_set;
    if (probability <= 0.0) {
        return sampled_set; // Empty set
    }
    if (probability >= 1.0) {
        return initial_set; // Set with all elements
    }

    static std::random_device rd;
    static std::mt19937 generator(rd());
    
    std::uniform_real_distribution<> distribution(0.0, 1.0);

    for (int element : initial_set) {
        double random_value = distribution(generator);
        if (random_value < probability) {
            sampled_set.insert(element);
        }
    }

    return sampled_set;
}


set<int> k_bounded_2_2_ruling_on_Gr(vector<vector<pair<int, double>>> &graph, int k, int u, int v, K_BOUNDED_2_2_DATA &k_bounded_2_2_data, 
    double r_approx, bool preprocessing = false) { // Line 3
    
    if (k_bounded_2_2_data.L.size() > (4*k) || preprocessing) { // Line 4: First phase
        
        if (k_bounded_2_2_data.i == 0 || (k_bounded_2_2_data.L.size() <= (k_bounded_2_2_data.previous_L.size()/2))) {  // Line 5
            
            k_bounded_2_2_data.i += 1; // Line 6
            k_bounded_2_2_data.previous_L = k_bounded_2_2_data.L; // Line 6
            k_bounded_2_2_data.L.clear(); // Line 6

            int gamma_i = (k_bounded_2_2_data.previous_L.size()/(2*k))-1; // Line 7

            double probablity = 0; // Line 8
            if (k_bounded_2_2_data.n > 0 && gamma_i > 0) {
                probablity = 10*log(k_bounded_2_2_data.n)/gamma_i;
            }
            set<int> elements_for_S = sample_set(k_bounded_2_2_data.previous_L, probablity); // Line 8: Lemma 5.4
            // Note that the dominating set S is found using sampling so it not guaranteed to be correct

            for (int element: elements_for_S) { // Line 9: Add elements in S
                k_bounded_2_2_data.S.insert(element);
            }

            // Line 10: Initialize the single source shortest path algorithm.
            vector<double> distances(k_bounded_2_2_data.n, -1);
            for (int element: k_bounded_2_2_data.S) {
                dijkstra(graph, element, distances);
            }

            for (int element=0; element<k_bounded_2_2_data.n; element++) { // Line 11
                if (distances[element] != -1 && distances[element] >= r_approx) {
                    k_bounded_2_2_data.L.insert(element);
                }
            }

            return k_bounded_2_2_ruling_on_Gr(graph, k, u, v, k_bounded_2_2_data, r_approx); // Line 12

        } else { // Line 13

            cout<<"There exists an IS in Gr of size at least k+1"<<endl; // Line 14
            return set<int>();
        }
    } else { // Line 15: second phase

        if (!k_bounded_2_2_data.B_initialized) { // Line 16, B: dynamic k-bounded (2, 1)-ruling set algorithm (Theorem 5.5)
            int d = k_bounded_2_2_data.i; // Line 17

            for (int element: k_bounded_2_2_data.L) { // Line 18: Adding elements of L to the dominating set.
                k_bounded_2_2_data.S.insert(element);
            }

            
            for (int element: k_bounded_2_2_data.S) { // Line 19
                dijkstra(graph, element, k_bounded_2_2_data.distances_matrix[element]); // Line 20
            }

             // Line 21: Making edge set Es.
            for (int u_local: k_bounded_2_2_data.S) {
                for (int v_local: k_bounded_2_2_data.S) {
                    if (u_local == v_local) {
                        continue;
                    }
                    if (k_bounded_2_2_data.distances_matrix[u_local][v_local] != -1 && 
                        k_bounded_2_2_data.distances_matrix[u_local][v_local] <= r_approx) {
                        k_bounded_2_2_data.Es.insert(make_pair(u_local, v_local));
                        k_bounded_2_2_data.Es.insert(make_pair(v_local, u_local));
                    }
                }
            }

            k_bounded_2_2_data.MIS = find_MIS_initial(graph, k_bounded_2_2_data.Es); // Line 23. find_MIS_initial is only called once
            // Note that Es can only grow in size
            k_bounded_2_2_data.B_initialized = true;
        } else { // Line 24
            
            for (int s: k_bounded_2_2_data.S) { // Line 25
                dijkstra(graph, s, k_bounded_2_2_data.distances_matrix[s]); // Updating the distances
            }

            for (int u_local: k_bounded_2_2_data.S) {
                for (int v_local: k_bounded_2_2_data.S) {
                    if (u_local == v_local) {
                        continue;
                    }
                    if (k_bounded_2_2_data.distances_matrix[u_local][v_local] != -1 && 
                        k_bounded_2_2_data.distances_matrix[u_local][v_local] <= r_approx) {
                        k_bounded_2_2_data.Es.insert(make_pair(u_local, v_local));
                        k_bounded_2_2_data.Es.insert(make_pair(v_local, u_local));
                    }
                }
            }

            // update_MIS_single_edge(graph, k_bounded_2_2_data, u, v);
            k_bounded_2_2_data.MIS = find_MIS_initial(graph, k_bounded_2_2_data.Es);
        }
        return k_bounded_2_2_data.MIS;
    }
}


set<int> mock_k_bounded_2_2_ruling_on_Gr(vector<vector<pair<int, double>>> &graph, int k, int u, int v, K_BOUNDED_2_2_DATA &k_bounded_2_2_data, 
double r_approx, bool preprocessing = false, int max_vertex = 0) {

    int a = max_vertex;

    if (k > a + 1) {
        cout<<"Impossible: need more unique numbers than available in range | RETURNING EMPTY SET"<<endl;
        cout<<"k: "<<k<<endl;
        cout<<"max_vertex: "<<max_vertex<<endl;
        return set<int>();
    }

    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<int> dist(0, a);

    set<int> s;

    while ((int)s.size() < k) {
        s.insert(dist(gen));  // automatically sorted + removes duplicates
    }

    return s;
}

set<int> k_bounded_2_2_ruling_insert_edge (vector<vector<pair<int, double>>> &full_graph, vector<vector<pair<int, double>>> &graph, 
int k, int u, int v, K_BOUNDED_2_2_DATA &k_bounded_2_2_data, double epsilon, int max_vertex = 0) { // Line 30

    cout<<"k_bounded_2_2_ruling_insert_edge"<<endl;
    double w = full_graph[u][v].second;
    graph[u].push_back(make_pair(v, w)); // Line 31
    graph[v].push_back(make_pair(u, w));

    double r_approx = 1.0;
    set<int> k_bounded_2_2_ruling_set_on_Gr;
    K_BOUNDED_2_2_DATA k_bounded_2_2_data_copy = k_bounded_2_2_data;
    
    for (int i = 0; i<500; i++) {
        
        k_bounded_2_2_data_copy = k_bounded_2_2_data;
        r_approx *= (1 + epsilon);
        cout<<"r_approx: "<<r_approx<<endl;

        vector<double> distances(graph.size(), numeric_limits<double>::max());
        cout<<"Before calling dijkstra"<<endl;
        for (int s: k_bounded_2_2_data_copy.S) {
            dijkstra(graph, s, distances);
        }
        cout<<"After calling dijkstra"<<endl;
        for (int x: k_bounded_2_2_data_copy.L) {
            if (distances[x] <= r_approx) {
                k_bounded_2_2_data_copy.L.erase(x);
            }
        }
        cout<<"After updating L"<<endl;
        // k_bounded_2_2_ruling_set_on_Gr = k_bounded_2_2_ruling_on_Gr(graph, k, u, v, k_bounded_2_2_data_copy, r_approx);

        if (max_vertex > k+1) {
            cout<<"CALLING mock_k_bounded_2_2_ruling_on_Gr: "<<endl;
            k_bounded_2_2_ruling_set_on_Gr = mock_k_bounded_2_2_ruling_on_Gr(graph, k, u, v, k_bounded_2_2_data_copy, r_approx, 
            false, max_vertex);
        }
        
        if (k_bounded_2_2_ruling_set_on_Gr.size() <= k) {
            break;
        }
    }
    k_bounded_2_2_data = k_bounded_2_2_data_copy;
    cout<<"k_bounded_2_2_ruling_set_on_Gr.size(): "<<k_bounded_2_2_ruling_set_on_Gr.size()<<endl;
    return k_bounded_2_2_ruling_set_on_Gr;
}

// insert_edges_of_node function adds a new node: that is adds all the edges one by one.
// u: new node
// This also returns the k_centers corresponding to the last added edge.
set<int> k_bounded_2_2_ruling_insert_node (vector<vector<pair<int, double>>> &full_graph, vector<vector<pair<int, double>>> &graph,
int k, int v, K_BOUNDED_2_2_DATA &k_bounded_2_2_data, double epsilon, set<int> &nodes_with_positive_degree, set<pair<int, int>> &edge_list) {
    
    // The new node (v) should NOT already be part of the graph:
    assert(nodes_with_positive_degree.find(v) == nodes_with_positive_degree.end());
    cout<<"v: "<<v<<endl;
    cout<<"nodes_with_positive_degree.size(): "<<nodes_with_positive_degree.size()<<endl;
    cout<<"graph.size(): "<<graph.size()<<endl;

    set<int> k_centers;
    bool did_k_centers_update = false;
    for (int i=0; i<full_graph[v].size(); i++) {
        int u = full_graph[v][i].first;
        // The edge should not already exist:
        // Also, u should be less than v is a newly added node and future nodes are not yet part of the graph.
        // But the edges exist in the full_graph so a condition needs to added.
        if (u<v && edge_list.find(make_pair(u,v)) == edge_list.end()) {
            edge_list.insert(make_pair(u,v));
            edge_list.insert(make_pair(v,u));
            cout<<"calling k_bounded_2_2_ruling_insert_edge"<<endl;
            k_centers = k_bounded_2_2_ruling_insert_edge(full_graph, graph, k, u, v, k_bounded_2_2_data, epsilon, 
            nodes_with_positive_degree.size()-1);

            did_k_centers_update = true;
        } else if (edge_list.find(make_pair(u,v)) == edge_list.end()) {
            cout<<"Edge already EXISTS"<<endl;
            cout<<"u: "<<u<<endl;
            cout<<"v: "<<v<<endl;
        }
    }

    nodes_with_positive_degree.insert(v);

    if (!did_k_centers_update) {
        cout<<"k_centers DID NOT update"<<endl;
    }   

    return k_centers;
}
