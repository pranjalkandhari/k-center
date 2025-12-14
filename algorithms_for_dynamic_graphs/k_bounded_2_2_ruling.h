// The terminology in this file is taken from the Algorithm 2 of the paper:
// Dynamic algorithms for k-center on graphs [Cruciani Et al.]. Page: 29
#include <bits/stdc++.h>
#include "../algorithms_for_static_graphs/common_functions.h"
#include "common_functions.h"
using namespace std;

void debug_out(const std::string& text,
               const std::string& filename = "debug_output.txt") {
    std::ofstream out(filename, std::ios::app); // append
    if (out) {
        out << text << '\n';
    }
}

bool MOCK_2_2_RULING_SET = false;

struct K_BOUNDED_2_2_DATA {
    int i;
    int n;

    set<int> L;
    set<int> previous_L;

    set<int> S; // Approximate dominating set.
    // distance_map_from_S saves shortest distances from S to nodes NOT in S:
    vector<double> distances_from_S;
    // shortest_distances_in_S saves the shortest distances of all pairs of nodes in S:
    map<int, set<pair<int, double>>> shortest_distances_in_S;
    set<pair<int, int>> Es; // Edge set of dominating set

    bool B_initialized; // B: MIS algorithm
    set<int> MIS; // MIS to save last computed MIS

    K_BOUNDED_2_2_DATA(int V) {
        // cout<<"Constructor"<<endl;
        i = 0;
        n = V;

        for (int x=0; x<V; x++) {
            L.insert(x);
        }

        distances_from_S = vector<double>(V, std::numeric_limits<double>::infinity());

        B_initialized = false;
    }

    void update_distances_from_S(vector<vector<pair<int, double>>> graph) {
        for (int s: S) {
            dijkstra(graph, s, distances_from_S);
        }
    }

    void update_shortest_distances_in_S(vector<vector<pair<int, double>>> graph) {
        for (int s: S) {
            vector<double> distances_from_node_s(graph.size(), std::numeric_limits<double>::infinity());
            dijkstra(graph, s, distances_from_node_s);
            for (int v=0; v<graph.size(); v++) {
                if (S.find(v) != S.end()) {
                    shortest_distances_in_S[s].insert(make_pair(v, distances_from_node_s[v]));
                }
            }
        }
    }
};


set<int> mock_k_bounded_2_2_ruling_on_Gr(int k, int max_vertex = 0) {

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


// find_MIS_initial finds MIS and stores it in k_bounded_2_2_data.MIS
void find_MIS_initial(vector<vector<pair<int, double>>> &graph,K_BOUNDED_2_2_DATA &k_bounded_2_2_data, map<int, set<int>> &element_neighbours_map) {
    // Now to find MIS:
    vector<int> order;
    for (auto element_neighbours: element_neighbours_map) {
        int element = element_neighbours.first;
        order.push_back(element);
    }

    // shuffle order
    std::random_device rd;
    std::mt19937 gen(rd());
    std::shuffle(order.begin(), order.end(), gen);

    k_bounded_2_2_data.MIS = set<int>();

    for (int element: order) {
        bool to_add_in_MIS = true;
        for (int neighbour: element_neighbours_map[element]) {
            if (k_bounded_2_2_data.MIS.find(neighbour) != k_bounded_2_2_data.MIS.end()) {
                to_add_in_MIS = false;
                break;
            }
        }
        if (to_add_in_MIS) {
            k_bounded_2_2_data.MIS.insert(element);
        }
    }
    debug_out("MIS size = " + std::to_string(k_bounded_2_2_data.MIS.size()));
}  


// update_MIS_single_edge finds MIS by updating and stores it in k_bounded_2_2_data.MIS
void update_MIS_single_edge(vector<vector<pair<int, double>>> &graph,K_BOUNDED_2_2_DATA &k_bounded_2_2_data, map<int, set<int>> &element_neighbours_map, int u, int v) {
    find_MIS_initial(graph, k_bounded_2_2_data, element_neighbours_map);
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

bool first_phase(vector<vector<pair<int, double>>> &graph, int k, K_BOUNDED_2_2_DATA &k_bounded_2_2_data, double r_approx) {
    while (k_bounded_2_2_data.L.size() > (4*k)) { // Line 4: The condition in the paper apears to be incorrect.

        cout<<"Phase 1 loop: "<<endl;
        cout<<"k_bounded_2_2_data.L.size(): "<<k_bounded_2_2_data.L.size()<<endl;
        cout<<"k_bounded_2_2_data.i: "<<k_bounded_2_2_data.i<<endl;

        if (k_bounded_2_2_data.i == 0 || (k_bounded_2_2_data.L.size() <= (k_bounded_2_2_data.previous_L.size()/2))) {  // Line 5
            cout<<"k_bounded_2_2_data.L.size(): "<<k_bounded_2_2_data.L.size()<<endl;
            cout<<"k_bounded_2_2_data.previous_L.size(): "<<k_bounded_2_2_data.previous_L.size()<<endl;
            k_bounded_2_2_data.i++; // Line 6
            k_bounded_2_2_data.previous_L = k_bounded_2_2_data.L;
            k_bounded_2_2_data.L.clear();

            double gamma_i = (k_bounded_2_2_data.previous_L.size()/(2*k)) - 1; // Line 7
            // cout<<"gamma_i: "<<gamma_i<<endl;

            set<int> elements_to_add;
            int n = graph.size();
            double probability = 10*log(n)/gamma_i;
            // probability = (k*log(n))/n;
            cout<<"probability: "<<probability<<endl;
            elements_to_add = sample_set(k_bounded_2_2_data.previous_L, probability); // Line 8

            int ctr_elements_added = 0;
            for (int element_to_add: elements_to_add) {
                ctr_elements_added++;
                k_bounded_2_2_data.S.insert(element_to_add); // Line 9
            }
            k_bounded_2_2_data.update_distances_from_S(graph);

            // Updating L: Line 11
            for (int x=0; x<graph.size()-1; x++) {
                if (k_bounded_2_2_data.distances_from_S[x] >= r_approx) {
                    k_bounded_2_2_data.L.insert(x);
                }
            }

            cout<<"ctr_elements_added: "<<ctr_elements_added<<endl;

        } else {
            return false; // Line 14: there exists an IS in Gr of size at least k + 1
        }
    }
    cout<<"BEFORE RETURN k_bounded_2_2_data.L.size(): "<<k_bounded_2_2_data.L.size()<<endl;
    return true;
}


bool second_phase(vector<vector<pair<int, double>>> &graph, int k, int u, int v, K_BOUNDED_2_2_DATA &k_bounded_2_2_data, double r_approx) {
    
    int d = k_bounded_2_2_data.i; // Line 17

    // Add remaining elements in L to the dominating set: Line 18
    // for (int element: k_bounded_2_2_data.L) {
    //     k_bounded_2_2_data.S.insert(element);
    // }
    k_bounded_2_2_data.update_distances_from_S(graph);

    k_bounded_2_2_data.update_shortest_distances_in_S(graph);

    // element_neighbours_map stores neighbours of all nodes of dominating set with dist <= r_approx
    map<int, set<int>> element_neighbours_map;

    // Adding elements to element_neighbours_map:
    for (auto it: k_bounded_2_2_data.shortest_distances_in_S) {
        int a = it.first;
        set<pair<int, double>> set_distances = it.second;
        for (pair<int, double> b_distance: set_distances) {
            if (b_distance.second <= r_approx) {
                element_neighbours_map[a].insert(b_distance.first);
                element_neighbours_map[b_distance.first].insert(a);
            }
        }
    }

    if (!k_bounded_2_2_data.B_initialized) {
        k_bounded_2_2_data.B_initialized = true;
        // Innitialize B (MIS algorithm):
        find_MIS_initial(graph, k_bounded_2_2_data, element_neighbours_map);
    } else {
        // Update B (MIS algorithm):
        update_MIS_single_edge(graph, k_bounded_2_2_data, element_neighbours_map, u, v);
    }

    cout<<"MIS!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!"<<endl;
    for (int x : k_bounded_2_2_data.MIS) {
        cout << x << " ";
    }
    cout << endl;

    return true;
}

set<int> k_bounded_2_2_ruling_on_Gr(vector<vector<pair<int, double>>> &graph, int k, int u, int v, K_BOUNDED_2_2_DATA &k_bounded_2_2_data, 
double r_approx, bool preprocessing = false) { // Line 3

    //set<int> k_bounded_2_2_ruling_set = first_phase(graph, )
    // if set is empty: return as IS of size >= k+1 exists on Gr.
    cout<<"RUNNING k_bounded_2_2_ruling_on_Gr"<<endl;

    
    bool is_first_phase_success = first_phase(graph, k, k_bounded_2_2_data, r_approx);
    cout<<"is_first_phase_success: "<<is_first_phase_success<<endl;
    cout<<"Dominating set.size(): "<<k_bounded_2_2_data.S.size()<<endl;
    cout<<endl;
    // if (!is_first_phase_success) {
    //     // First phase was not able to find a (2,2)-ruling on Gr as IS of size >= k+1 exists in Gr (w.h.p).
    //     return set<int>();
    // }

    cout<<"Start second phase: "<<endl;
    second_phase(graph, k, u, v, k_bounded_2_2_data, r_approx);

    return k_bounded_2_2_data.MIS;
}


set<int> k_bounded_2_2_ruling_insert_edge (vector<vector<pair<int, double>>> &full_graph, vector<vector<pair<int, double>>> &graph, 
int k, int u, int v, map<double, K_BOUNDED_2_2_DATA> &map_k_bounded_2_2_data, double epsilon, int max_vertex = 0) { // Line 30

    cout<<"k_bounded_2_2_ruling_insert_edge"<<endl;

    // Inserting the edge:
    double w = full_graph[u][v].second;
    graph[u].push_back(make_pair(v, w)); // Line 31
    graph[v].push_back(make_pair(u, w));

    set<int> k_centers;

    for (int i=0; i<100; i++) { // This loop is to be run till pow((1+epsilon), i) <= nW.
        
        double r_approx = pow((1+epsilon), (double)i);
        cout<<"r_approx: "<<r_approx<<endl;
        
        auto it = map_k_bounded_2_2_data.find(r_approx);
        if (it == map_k_bounded_2_2_data.end()) {
            it = map_k_bounded_2_2_data.emplace(r_approx, K_BOUNDED_2_2_DATA(full_graph.size())).first;
        }

        K_BOUNDED_2_2_DATA &k_bounded_2_2_data_for_r_approx = it->second;

        cout<<"i: "<<k_bounded_2_2_data_for_r_approx.i<<endl;
        
        // Preprocessing (is not already done):
        if (k_bounded_2_2_data_for_r_approx.i == 0) {
            vector<vector<pair<int, double>>> empty_graph(graph.size(), vector<pair<int, double>>());
            bool first_phase_success = first_phase(empty_graph, k, k_bounded_2_2_data_for_r_approx, r_approx);
            cout<<"Preprocessing | first_phase_success: "<<endl;
        }

        // Updating distances
        k_bounded_2_2_data_for_r_approx.update_distances_from_S(graph);

        // Updating L: Line 33
        vector<int> to_remove;
        for (int x: k_bounded_2_2_data_for_r_approx.L) {
            if (k_bounded_2_2_data_for_r_approx.distances_from_S[x] <= r_approx) {
                to_remove.push_back(x);
            }
        }
        for (int x: to_remove) {
            k_bounded_2_2_data_for_r_approx.L.erase(x);
        }


        // Calling the k_bounded_2_2_ruling_on_Gr function: Line 35
        set<int> ruling_set_result = k_bounded_2_2_ruling_on_Gr(graph, k, u, v, k_bounded_2_2_data_for_r_approx, r_approx);

        if (ruling_set_result.size() > 0) {
            // The ruling set exists
            cout<<"The ruling set exists."<<endl;
            k_centers = ruling_set_result;
            cout<<"---------------------------------"<<endl;
            break;
        }
        cout<<"---------------------------------"<<endl;
    }

    if (MOCK_2_2_RULING_SET) {
        k_centers = mock_k_bounded_2_2_ruling_on_Gr(k, max_vertex);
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
