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