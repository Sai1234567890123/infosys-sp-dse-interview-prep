// LC 3558 Number of Ways to Assign Edge Weights I
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int assignEdgeWeights(vector<vector<int>>& edges) {
        const long long MOD = 1e9 + 7;
        int n = edges.size() + 1;
        vector<vector<int>> adj(n + 1);
        for (auto &e : edges) { adj[e[0]].push_back(e[1]); adj[e[1]].push_back(e[0]); }
        // BFS from the root to find the maximum depth d (number of edges on the path)
        vector<int> depth(n + 1, -1);
        queue<int> q; q.push(1); depth[1] = 0;
        int d = 0;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            d = max(d, depth[u]);
            for (int v : adj[u]) if (depth[v] == -1) { depth[v] = depth[u] + 1; q.push(v); }
        }
        // d edges with weight 1 or 2: the sum is odd iff the number of 1s is odd -> exactly half of 2^d
        long long ans = 1;
        for (int i = 0; i < d - 1; i++) ans = ans * 2 % MOD;   // 2^(d-1)
        return (int)ans;
    }
};
// ---- tests ----
int brute(vector<vector<int>>& e) {
    int n = e.size() + 1; vector<int> dep(n + 1, -1); dep[1] = 0;
    bool ch = true; while (ch) { ch = false; for (auto &x : e) for (int s = 0; s < 2; s++) { int u = x[s], v = x[1 - s]; if (dep[u] != -1 && dep[v] == -1) { dep[v] = dep[u] + 1; ch = true; } } }
    int d = *max_element(dep.begin() + 1, dep.end()), c = 0;
    for (int m = 0; m < (1 << d); m++) { int s = 0; for (int i = 0; i < d; i++) s += (m >> i & 1) ? 2 : 1; if (s % 2) c++; }
    return c;
}
int main() {
    bool ok = true;
    auto chk = [&](vector<vector<int>> e, int exp) { int r = Solution().assignEdgeWeights(e); if (r != exp) { ok = false; cout << "got " << r << " exp " << exp << "\n"; } };
    chk({{1,2}}, 1);
    chk({{1,2},{1,3},{3,4},{3,5}}, 2);
    mt19937 rng(151);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 2 + rng() % 12; vector<int> lab(n); iota(lab.begin(), lab.end(), 1); shuffle(lab.begin() + 1, lab.end(), rng);
        vector<vector<int>> e; for (int i = 1; i < n; i++) { int p = rng() % i; if (rng() % 2) e.push_back({lab[p], lab[i]}); else e.push_back({lab[i], lab[p]}); }
        chk(e, brute(e));
    }
    { vector<vector<int>> e; for (int i = 1; i < 100000; i++) e.push_back({i, i + 1}); long long p = 1; for (int i = 0; i < 99998; i++) p = p * 2 % 1000000007; chk(e, (int)p); }
    cout << (ok ? "OK 3558" : "FAIL 3558") << "\n";
}
