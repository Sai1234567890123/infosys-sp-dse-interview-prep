// LC 2477 Minimum Fuel Cost to Report to the Capital
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long minimumFuelCost(vector<vector<int>>& roads, int seats) {
        int n = roads.size() + 1;
        vector<vector<int>> g(n);
        for (auto &r : roads) { g[r[0]].push_back(r[1]); g[r[1]].push_back(r[0]); }
        // iterative DFS order from the capital so children are handled before parents
        vector<int> order, parent(n, -1), people(n, 1);
        vector<int> st{0}; parent[0] = 0;
        while (!st.empty()) {
            int u = st.back(); st.pop_back(); order.push_back(u);
            for (int v : g[u]) if (parent[v] == -1) { parent[v] = u; st.push_back(v); }
        }
        long long fuel = 0;
        for (int i = n - 1; i > 0; i--) {         // order[0] is the capital
            int u = order[i];
            fuel += (people[u] + seats - 1) / seats;   // cars needed on the road u -> parent
            people[parent[u]] += people[u];            // everyone in u's subtree continues upward
        }
        return fuel;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<vector<int>> r{{0,1},{0,2},{0,3}}; ok &= Solution().minimumFuelCost(r, 5) == 3; }
    { vector<vector<int>> r{{3,1},{3,2},{1,0},{0,4},{0,5},{4,6}}; ok &= Solution().minimumFuelCost(r, 2) == 7; }
    { vector<vector<int>> r; ok &= Solution().minimumFuelCost(r, 1) == 0; }
    // path of length 5 with 1 seat: each rep drives alone, fuel = 1+2+3+4+5
    { vector<vector<int>> r{{0,1},{1,2},{2,3},{3,4},{4,5}}; ok &= Solution().minimumFuelCost(r, 1) == 15; }
    if (ok) cout << "OK 2477\n"; else cout << "FAIL 2477\n";
}
