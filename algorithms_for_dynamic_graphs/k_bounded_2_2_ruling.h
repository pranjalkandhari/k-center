// The terminology in this file is taken from the Algorithm 2 of the paper:
// Dynamic algorithms for k-center on graphs [Cruciani Et al.]. Page: 29
#include <bits/stdc++.h>
#include "../algorithms_for_static_graphs/common_functions.h"
#include "common_functions.h"
using namespace std;

bool MOCK_2_2_RULING_SET = true;

struct K_BOUNDED_2_2_DATA {
    int i;
    int n;

    set<int> L;
    set<int> previous_L;

    set<int> S; // S is the approximate dominating set
    map<int, vector<double>> distance_map_from_S; // This is a map to save shortest distances from S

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

set<int> first_phase(vector<vector<pair<int, double>>> &graph, int k, K_BOUNDED_2_2_DATA &k_bounded_2_2_data, double r_approx) {
    while (k_bounded_2_2_data.L.size() > (4*k)) { // Line 4: The condition in the paper apears to be incorrect.
        if (k_bounded_2_2_data.i == 0 || (k_bounded_2_2_data.L.size() <= (k_bounded_2_2_data.previous_L.size()/2))) {  // Line 5
            
            k_bounded_2_2_data.i++; // Line 6
            k_bounded_2_2_data.previous_L = k_bounded_2_2_data.L;
            k_bounded_2_2_data.L.clear();

            double gamma_i = (k_bounded_2_2_data.previous_L.size()/(2*k)) - 1;
            cout<<"gamma_i: "<<gamma_i<<endl;

            set<int> elements_to_add;
            if (gamma_i > 0) {
                elements_to_add = sample_set(k_bounded_2_2_data.previous_L, 10*log(graph.size())/gamma_i);
            }

            for (int element_to_add: elements_to_add) {
                
            }
        }
    }
}


set<int> k_bounded_2_2_ruling_on_Gr(vector<vector<pair<int, double>>> &graph, int k, int u, int v, K_BOUNDED_2_2_DATA &k_bounded_2_2_data, 
double r_approx, bool preprocessing = false) { // Line 3

    //set<int> k_bounded_2_2_ruling_set = first_phase(graph, )
    // if set is empty: return as IS of size >= k+1 exists on Gr.


    return set<int>();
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
int k, int u, int v, map<double, K_BOUNDED_2_2_DATA> &map_k_bounded_2_2_data, double epsilon, int max_vertex = 0) { // Line 30

    cout<<"k_bounded_2_2_ruling_insert_edge"<<endl;

    // Inserting the edge:
    double w = full_graph[u][v].second;
    graph[u].push_back(make_pair(v, w)); // Line 31
    graph[v].push_back(make_pair(u, w));

    set<int> k_centers;

    for (int i=0; i<100; i++) { // This loop is to be run till nW.
        double r_approx = pow((1+epsilon), (double)i);
        if (map_k_bounded_2_2_data.find(r_approx) == map_k_bounded_2_2_data.end()) {
            K_BOUNDED_2_2_DATA new_k_bounded_2_2_data(full_graph.size());
            map_k_bounded_2_2_data[r_approx] = new_k_bounded_2_2_data;
        }

        K_BOUNDED_2_2_DATA k_bounded_2_2_data_for_r_approx = map_k_bounded_2_2_data[r_approx];

        // Updating distances
        for (int s: k_bounded_2_2_data_for_r_approx.S) {
            vector<double> distances_from_s;
            dijkstra(graph, s, distances_from_s);
            k_bounded_2_2_data_for_r_approx.distance_map_from_S[s] = distances_from_s;
        }

        // Updating set L (Line 33):

        set<int> ruling_set_result = k_bounded_2_2_ruling_on_Gr(graph, k, u, v, k_bounded_2_2_data_for_r_approx, r_approx);

        if (MOCK_2_2_RULING_SET) {
            ruling_set_result = mock_k_bounded_2_2_ruling_on_Gr(graph, k, u, v, k_bounded_2_2_data_for_r_approx, r_approx, false, max_vertex);
        }

        if (ruling_set_result.size() > 0) {
            // The ruling exists
            k_centers = ruling_set_result;
            break;
        }
    }

    int extra_element = 0;
    while (k_centers.size() < k) {
        // The size of (2,2)-ruling set algorithm is less than k so we need to add elements to make set size k 
        if (k_centers.find(extra_element) == k_centers.end()) {
            k_centers.insert(extra_element);
        }
        extra_element++;
    }

    return k_centers;
}

// insert_edges_of_node function adds a new node: that is adds all the edges one by one.
// u: new node
// This also returns the k_centers corresponding to the last added edge.
set<int> k_bounded_2_2_ruling_insert_node (vector<vector<pair<int, double>>> &full_graph, vector<vector<pair<int, double>>> &graph,
int k, int v, map<double, K_BOUNDED_2_2_DATA> &map_k_bounded_2_2_data, 
double epsilon, set<int> &nodes_with_positive_degree, set<pair<int, int>> &edge_list) {
    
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
            k_centers = k_bounded_2_2_ruling_insert_edge(full_graph, graph, k, u, v, map_k_bounded_2_2_data, epsilon, 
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
