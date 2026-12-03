// LC 3528 Unit Conversion I
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> baseUnitConversions(vector<vector<int>>& conversions) {
        const long long MOD = 1e9 + 7;
        int n = conversions.size() + 1;
        vector<vector<pair<int,int>>> adj(n);       // directed edges source -> (target, factor)
        for (auto& c : conversions) adj[c[0]].push_back({c[1], c[2]});
        vector<long long> val(n, 0);
        val[0] = 1;                                 // 1 unit of 0 = 1 unit of 0
        queue<int> q; q.push(0);
        while (!q.empty()) {                        // tree rooted at 0: BFS multiplies down
            int u = q.front(); q.pop();
            for (auto [v, f] : adj[u]) {
                val[v] = val[u] * f % MOD;
                q.push(v);
            }
        }
        return vector<int>(val.begin(), val.end());
    }
};
// ---- tests ----
int main() {
    Solution sol; bool ok = true;
    vector<vector<int>> a = {{0,1,2},{1,2,3}};
    ok &= sol.baseUnitConversions(a) == vector<int>({1,2,6});
    vector<vector<int>> b = {{0,1,2},{0,2,3},{1,3,4},{1,4,5},{2,5,2},{4,6,3},{5,7,4}};
    ok &= sol.baseUnitConversions(b) == vector<int>({1,2,3,8,10,6,30,24});
    // large factors: chain 0->1->2 with 1e9 each
    vector<vector<int>> c = {{0,1,1000000000},{1,2,1000000000}};
    ok &= sol.baseUnitConversions(c) == vector<int>({1, 1000000000, int(1000000000LL * 1000000000 % 1000000007)});
    puts(ok ? "OK 3528" : "FAIL 3528");
}
