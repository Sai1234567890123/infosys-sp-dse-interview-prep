// LC 1466 Reorder Routes to Make All Paths Lead to the City Zero
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minReorder(int n, vector<vector<int>>& connections) {
        vector<vector<pair<int,int>>> adj(n);      // (neighbor, cost): 1 if the road points away from 0's side
        for (auto& c : connections) {
            adj[c[0]].push_back({c[1], 1});         // original direction a -> b
            adj[c[1]].push_back({c[0], 0});         // reverse direction is free
        }
        vector<bool> seen(n, false);
        stack<int> st; st.push(0); seen[0] = true;
        int res = 0;
        while (!st.empty()) {                       // walk outward from 0
            int u = st.top(); st.pop();
            for (auto [v, cost] : adj[u])
                if (!seen[v]) {
                    seen[v] = true;
                    res += cost;                    // road u -> v points away from 0: must flip
                    st.push(v);
                }
        }
        return res;
    }
};
// ---- tests ----
int brute(int n, const vector<vector<int>>& c) {      // try every flip set, check all reach 0
    int m = c.size(), best = INT_MAX;
    for (int msk = 0; msk < (1 << m); msk++) {
        vector<vector<int>> radj(n);
        for (int i = 0; i < m; i++) { int a = c[i][0], b = c[i][1]; if (msk >> i & 1) swap(a, b); radj[b].push_back(a); }
        vector<bool> s(n); s[0] = true; queue<int> q; q.push(0); int cnt = 1;
        while (!q.empty()) { int u = q.front(); q.pop(); for (int v : radj[u]) if (!s[v]) { s[v] = true; cnt++; q.push(v); } }
        if (cnt == n) best = min(best, __builtin_popcount(msk));
    }
    return best;
}
int main() {
    Solution sol; bool ok = true;
    vector<vector<int>> a = {{0,1},{1,3},{2,3},{4,0},{4,5}}, b = {{1,0},{1,2},{3,2},{3,4}}, c = {{1,0},{2,0}};
    ok &= sol.minReorder(6, a) == 3;
    ok &= sol.minReorder(5, b) == 2;
    ok &= sol.minReorder(3, c) == 0;
    mt19937 rng(109);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 8 + 2; vector<vector<int>> e;
        for (int i = 1; i < n; i++) { int p = rng() % i; if (rng() % 2) e.push_back({p, i}); else e.push_back({i, p}); }
        if (sol.minReorder(n, e) != brute(n, e)) ok = false;
    }
    puts(ok ? "OK 1466" : "FAIL 1466");
}
