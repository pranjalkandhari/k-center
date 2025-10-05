#include <bits/stdc++.h>
#include "algorithms_for_static_graphs/alpha_approximate_gonzalez.h"
#include "utils/json.hpp"
#include "utils/graph_preprocessing.h"
namespace fs = std::filesystem;
#define ll long long

using namespace std;
using json = nlohmann::json;

string INCREMENTAL_SETTING = "incremental_setting";
string DECREMENTAL_SETTING = "decremental_setting";
string DYNAMIC_SETTING = INCREMENTAL_SETTING;

string OUTPUT_DATA = "output_data.json";
json output_json;

int main() {
    string path = "data/road_networks/";
    vector<string> graph_files;

    ifstream cin_json(OUTPUT_DATA);

    if (cin_json.good()) {
        try {
            // Valid file exsits.
            cin_json>>output_json;
        } catch (...) {
            // Problem in parsing: Start fresh.
            output_json = json::object();
        }
    } else {
        // File doesn’t exist
        output_json = json::object();
    }

    // modify
    // output_json["C"] = "Cat";
    // output_json["D"] = "Dog";
    // output_json["M"] = "Mat";
    vector<int> vec;
    output_json["v1"] = vec;
    vec.push_back(10);
    vec.push_back(100);
    output_json["v2"] = vec;

    // Save output json:
    ofstream cout_json(OUTPUT_DATA);
    cout_json << output_json.dump(4);
}
