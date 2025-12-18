#pragma once
#include <bits/stdc++.h>

using namespace std;

string set_to_string(const set<int>& s) {
    ostringstream oss;
    bool first = true;
    for (int val : s) {
        if (!first) oss << " ";
        oss << val;
        first = false;
    }
    return oss.str();
}


void write_csv_row(ofstream& file,
                    const string& filename,
                    const string& algorithm,
                    const string& k_string,
                    const string& dynamic_setting,
                    const string& size_string,
                    const set<int>& k_centers,
                    int random_run_id,
                    const double time_in_ms,
                    const double maximum_distance,
                    const int maximum_distance_node,
                    const double average_distance,
                    bool discard_writing_row = false)
{   
    if (discard_writing_row) {
        return;
    }
    // CSV-escape strings if needed (optional if your values have commas)
    auto csv_escape = [](const string& s) {
        if (s.find(',') != string::npos)
            return "\"" + s + "\"";
        return s;
    };

    file << csv_escape(filename) << ","
         << csv_escape(algorithm) << ","
         << csv_escape(k_string) << ","
         << csv_escape(dynamic_setting) << ","
         << csv_escape(size_string) << ","
         << random_run_id <<","
         << time_in_ms << ","
         << maximum_distance << ","
         << maximum_distance_node << ","
         << average_distance << ","
         << csv_escape(set_to_string(k_centers)) << "\n";
}


set<string> create_set_of_completed_instances (const string& csv_file_path) {
    ifstream file(csv_file_path);
    vector<vector<string>> data;
    string line;

    set<string> set_of_completed_instances;

    while (getline(file, line)) {
        stringstream ss(line);
        string cell;
        vector<string> row;

        while (getline(ss, cell, ',')) {

            row.push_back(cell);
        }

        if (data.size() >= 1) { // Skipping first row as they are column names.
            string ci;
            
            for (int i=0; i<5; i++) {
                ci += row[i];
            }
            set_of_completed_instances.insert(ci);
        }

        data.push_back(row);
    }
    return set_of_completed_instances;
}
