#include <bits/stdc++.h>
using namespace std;

struct K_BOUNDED_2_2_DATA {
    int i = 0;
    std::set<int> L;
    std::set<int> previous_L;
};

int main() {
    K_BOUNDED_2_2_DATA data;
    data.L.insert(10);
    data.L.insert(20);

    // 1. Assignment (Copy occurs here)
    data.previous_L = data.L;

    // 2. Modify the source set (L)
    data.L.insert(30);

    // 3. Check both sets
    std::cout << "L size: " << data.L.size() << std::endl;         // Output: 3
    std::cout << "previous_L size: " << data.previous_L.size() << std::endl; // Output: 2 (Unaffected)

    cout<<"log(10): "<<log(10)<<endl;

    return 0;
}

// set<int> k_bounded_2_2_ruling_on_Gr(vector<vector<pair<int, double>>> &graph, int k, int u, int v, K_BOUNDED_2_2_DATA &k_bounded_2_2_data, 
//     double r_approx, bool preprocessing = false) { // Line 3
    
//     if (k_bounded_2_2_data.L.size() > (4*k) || preprocessing) { // Line 4: First phase
        
//         if (k_bounded_2_2_data.i == 0 || (k_bounded_2_2_data.L.size() <= (k_bounded_2_2_data.previous_L.size()/2))) {  // Line 5
            
//             k_bounded_2_2_data.i += 1; // Line 6
//             k_bounded_2_2_data.previous_L = k_bounded_2_2_data.L; // Line 6
//             k_bounded_2_2_data.L.clear(); // Line 6

//             int gamma_i = (k_bounded_2_2_data.previous_L.size()/(2*k))-1; // Line 7

//             double probablity = 0; // Line 8
//             if (k_bounded_2_2_data.n > 0 && gamma_i > 0) {
//                 probablity = 10*log(k_bounded_2_2_data.n)/gamma_i;
//             }
//             set<int> elements_for_S = sample_set(k_bounded_2_2_data.previous_L, probablity); // Line 8: Lemma 5.4
//             // Note that the dominating set S is found using sampling so it not guaranteed to be correct

//             for (int element: elements_for_S) { // Line 9: Add elements in S
//                 k_bounded_2_2_data.S.insert(element);
//             }

//             // Line 10: Initialize the single source shortest path algorithm.
//             vector<double> distances(k_bounded_2_2_data.n, -1);
//             for (int element: k_bounded_2_2_data.S) {
//                 dijkstra(graph, element, distances);
//             }

//             for (int element=0; element<k_bounded_2_2_data.n; element++) { // Line 11
//                 if (distances[element] != -1 && distances[element] >= r_approx) {
//                     k_bounded_2_2_data.L.insert(element);
//                 }
//             }

//             return k_bounded_2_2_ruling_on_Gr(graph, k, u, v, k_bounded_2_2_data, r_approx); // Line 12

//         } else { // Line 13

//             cout<<"There exists an IS in Gr of size at least k+1"<<endl; // Line 14
//             return set<int>();
//         }
//     } else { // Line 15: second phase

//         if (!k_bounded_2_2_data.B_initialized) { // Line 16, B: dynamic k-bounded (2, 1)-ruling set algorithm (Theorem 5.5)
//             int d = k_bounded_2_2_data.i; // Line 17

//             for (int element: k_bounded_2_2_data.L) { // Line 18: Adding elements of L to the dominating set.
//                 k_bounded_2_2_data.S.insert(element);
//             }

            
//             for (int element: k_bounded_2_2_data.S) { // Line 19
//                 dijkstra(graph, element, k_bounded_2_2_data.distances_matrix[element]); // Line 20
//             }

//              // Line 21: Making edge set Es.
//             for (int u_local: k_bounded_2_2_data.S) {
//                 for (int v_local: k_bounded_2_2_data.S) {
//                     if (u_local == v_local) {
//                         continue;
//                     }
//                     if (k_bounded_2_2_data.distances_matrix[u_local][v_local] != -1 && 
//                         k_bounded_2_2_data.distances_matrix[u_local][v_local] <= r_approx) {
//                         k_bounded_2_2_data.Es.insert(make_pair(u_local, v_local));
//                         k_bounded_2_2_data.Es.insert(make_pair(v_local, u_local));
//                     }
//                 }
//             }

//             k_bounded_2_2_data.MIS = find_MIS_initial(graph, k_bounded_2_2_data.Es); // Line 23. find_MIS_initial is only called once
//             // Note that Es can only grow in size
//             k_bounded_2_2_data.B_initialized = true;
//         } else { // Line 24
            
//             for (int s: k_bounded_2_2_data.S) { // Line 25
//                 dijkstra(graph, s, k_bounded_2_2_data.distances_matrix[s]); // Updating the distances
//             }

//             for (int u_local: k_bounded_2_2_data.S) {
//                 for (int v_local: k_bounded_2_2_data.S) {
//                     if (u_local == v_local) {
//                         continue;
//                     }
//                     if (k_bounded_2_2_data.distances_matrix[u_local][v_local] != -1 && 
//                         k_bounded_2_2_data.distances_matrix[u_local][v_local] <= r_approx) {
//                         k_bounded_2_2_data.Es.insert(make_pair(u_local, v_local));
//                         k_bounded_2_2_data.Es.insert(make_pair(v_local, u_local));
//                     }
//                 }
//             }

//             // update_MIS_single_edge(graph, k_bounded_2_2_data, u, v);
//             k_bounded_2_2_data.MIS = find_MIS_initial(graph, k_bounded_2_2_data.Es);
//         }
//         return k_bounded_2_2_data.MIS;
//     }
// }











// set<int> k_bounded_2_2_ruling_insert_edge (vector<vector<pair<int, double>>> &full_graph, vector<vector<pair<int, double>>> &graph, 
// int k, int u, int v, map<double, K_BOUNDED_2_2_DATA> &map_k_bounded_2_2_data, double epsilon, int max_vertex = 0) { // Line 30

//     cout<<"k_bounded_2_2_ruling_insert_edge"<<endl;
//     double w = full_graph[u][v].second;
//     graph[u].push_back(make_pair(v, w)); // Line 31
//     graph[v].push_back(make_pair(u, w));

//     double r_approx = 1.0;
//     set<int> k_bounded_2_2_ruling_set_on_Gr;
//     K_BOUNDED_2_2_DATA k_bounded_2_2_data_copy = k_bounded_2_2_data;
    
//     for (int i = 0; i<500; i++) {
        
//         k_bounded_2_2_data_copy = k_bounded_2_2_data;
//         r_approx *= (1 + epsilon);
//         cout<<"r_approx: "<<r_approx<<endl;

//         vector<double> distances(graph.size(), numeric_limits<double>::max());
//         cout<<"Before calling dijkstra"<<endl;
//         for (int s: k_bounded_2_2_data_copy.S) {
//             dijkstra(graph, s, distances);
//         }
//         cout<<"After calling dijkstra"<<endl;
//         for (int x: k_bounded_2_2_data_copy.L) {
//             if (distances[x] <= r_approx) {
//                 k_bounded_2_2_data_copy.L.erase(x);
//             }
//         }
//         cout<<"After updating L"<<endl;

//         k_bounded_2_2_ruling_set_on_Gr = k_bounded_2_2_ruling_on_Gr(graph, k, u, v, k_bounded_2_2_data_copy, r_approx);

//         if (MOCK_2_2_RULING_SET) {
//             cout<<"CALLING mock_k_bounded_2_2_ruling_on_Gr: "<<endl;
//             k_bounded_2_2_ruling_set_on_Gr = mock_k_bounded_2_2_ruling_on_Gr(graph, k, u, v, k_bounded_2_2_data_copy, r_approx, 
//             false, max_vertex);
//         }
        
//         if (k_bounded_2_2_ruling_set_on_Gr.size() <= k && k_bounded_2_2_ruling_set_on_Gr.size() > 0) {
//             cout<<"BREAKING"<<endl;
//             cout<<"k_bounded_2_2_ruling_set_on_Gr.size(): "<<k_bounded_2_2_ruling_set_on_Gr.size()<<endl;
            
//             for (int node: k_bounded_2_2_ruling_set_on_Gr) {
//                 cout<<"node: "<<node<<endl;
//             }
            
//             break;
//         }
//     }
//     k_bounded_2_2_data = k_bounded_2_2_data_copy;
//     cout<<"k_bounded_2_2_ruling_set_on_Gr.size(): "<<k_bounded_2_2_ruling_set_on_Gr.size()<<endl;
//     return k_bounded_2_2_ruling_set_on_Gr;
// }