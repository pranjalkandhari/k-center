// The terminology in this file is taken from the Algorithm 2 of the paper:
// Dynamic algorithms for k-center on graphs [Cruciani Et al.]. Page: 29
#include <bits/stdc++.h>
#include "../algorithms_for_static_graphs/common_functions.h"
#include "common_functions.h"
#include "k_bounded_2_2_ruling.h"
using namespace std;

void assign_test_graphs(vector<vector<vector<pair<int,double>>>> &all_graphs);

bool test_find_MIS_initial(vector<vector<vector<pair<int,double>>>> &all_graphs);

set<pair<int,int>> get_all_edges(vector<vector<pair<int,double>>> &graph);

set<int> mock_k_bounded_2_2_ruling_on_Gr(vector<vector<pair<int, double>>> &graph, int k, int u, int v, K_BOUNDED_2_2_DATA &k_bounded_2_2_data, 
double r_approx, bool preprocessing = false, int max_vertex = 0);

int main() {
    vector<vector<vector<pair<int,double>>>> all_graphs;

    assign_test_graphs(all_graphs);

    // test_find_MIS_initial(all_graphs);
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


// bool test_find_MIS_initial(vector<vector<vector<pair<int,double>>>> &all_graphs) {
//     bool test_passed = true;
//     for (vector<vector<pair<int,double>>> graph: all_graphs) {
//         // Test the function for 1 graph here:
//         set<pair<int, int>> valid_edges = get_all_edges(graph);
//         set<int> MIS = find_MIS_initial(graph, valid_edges);
//         // cout<<"MIS.size(): "<<MIS.size()<<endl;
//         bool is_mis_valid = true;
//         for (int mis_element: MIS) {
//             cout<<mis_element<<" ";
//             for (int i=0; i<graph[mis_element].size(); i++) {
//                 int neighbour = graph[mis_element][i].first;
//                 if (MIS.find(neighbour) != MIS.end()) {
//                     cout<<"INVALID"<<endl;
//                     is_mis_valid = false;
//                     break;
//                 } else {
//                     //cout<<"NOT INVALID"<<endl;
//                 }
//             }

//             if (!is_mis_valid) {
//                 break;
//             }
//         }
//         cout<<endl;
        
        
//         cout<<"-----"<<endl;
//     }
//     return test_passed;
// }


set<pair<int,int>> get_all_edges(vector<vector<pair<int,double>>> &graph) {
    set<pair<int,int>> edges;

    for (int u = 0; u < (int)graph.size(); ++u) {
        for (const auto &p : graph[u]) {
            int v = p.first;

            // Normalize: store an undirected edge only once
            int a = min(u, v);
            int b = max(u, v);

            edges.insert({a, b});
        }
    }

    return edges;
}


void assign_test_graphs(vector<vector<vector<pair<int,double>>>> &all_graphs) {
    all_graphs = { // All graphs are undirected.

        // ---------- Graph 1 (n = 3) : triangle ----------
        {
            { {1,2}, {2,3} },   // 0
            { {0,2}, {2,1} },   // 1
            { {0,3}, {1,1} }    // 2
        },

        // ---------- Graph 2 (n = 4) : path ----------
        {
            { {1,1} },               // 0
            { {0,1}, {2,2} },        // 1
            { {1,2}, {3,3} },        // 2
            { {2,3} }                // 3
        },

        // ---------- Graph 3 (n = 5) : star ----------
        {
            { {1,1}, {2,1}, {3,2}, {4,2} }, // 0 (center)
            { {0,1} },                      // 1
            { {0,1} },                      // 2
            { {0,2} },                      // 3
            { {0,2} }                       // 4
        },

        // ---------- Graph 4 (n = 6) : cycle ----------
        {
            { {1,1}, {5,1} },   // 0
            { {0,1}, {2,2} },   // 1
            { {1,2}, {3,1} },   // 2
            { {2,1}, {4,3} },   // 3
            { {3,3}, {5,2} },   // 4
            { {4,2}, {0,1} }    // 5
        },

        // ---------- Graph 5 (n = 7) : tree-ish ----------
        {
            { {1,1}, {2,2} },       // 0
            { {0,1}, {3,1} },       // 1
            { {0,2}, {4,3} },       // 2
            { {1,1}, {5,2} },       // 3
            { {2,3}, {6,1} },       // 4
            { {3,2} },              // 5
            { {4,1} }               // 6
        },

        // ---------- Graph 6 (n = 4) : connected with extra edge ----------
        {
            { {1,1}, {2,3} },       // 0
            { {0,1}, {2,2} },       // 1
            { {0,3}, {1,2}, {3,1} },// 2
            { {2,1} }               // 3
        },

        // ---------- Graph 7 (n = 5) : path + extra shortcut ----------
        {
            { {1,1}, {2,4} },       // 0
            { {0,1}, {2,2} },       // 1
            { {1,2}, {3,3}, {0,4} },// 2
            { {2,3}, {4,1} },       // 3
            { {3,1} }               // 4
        },

        // ---------- Graph 8 (n = 6) : two triangles linked ----------
        {
            { {1,1}, {2,2} },       // 0
            { {0,1}, {2,3} },       // 1
            { {0,2}, {1,3}, {3,2} },// 2 (bridge)
            { {2,2}, {4,1}, {5,4} },// 3
            { {3,1}, {5,2} },       // 4
            { {3,4}, {4,2} }        // 5
        },

        // ---------- Graph 9 (n = 3) : path ----------
        {
            { {1,2} },              // 0
            { {0,2}, {2,1} },       // 1
            { {1,1} }               // 2
        },

        // ---------- Graph 10 (n = 7) : connected with some branching ----------
        {
            { {1,1}, {2,2} },       // 0
            { {0,1}, {3,3} },       // 1
            { {0,2}, {4,1} },       // 2
            { {1,3}, {5,2} },       // 3
            { {2,1}, {6,3} },       // 4
            { {3,2}, {6,1} },       // 5
            { {4,3}, {5,1} }        // 6
        }
    };

}