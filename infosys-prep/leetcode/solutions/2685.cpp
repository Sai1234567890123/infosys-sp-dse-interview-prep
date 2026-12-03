// LC 2685 Count the Number of Complete Components
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int countCompleteComponents(int n, vector<vector<int>>& edges) {
        vector<vector<int>> adj(n);
        for (auto& e : edges) { adj[e[0]].push_back(e[1]); adj[e[1]].push_back(e[0]); }
        vector<bool> vis(n, false);
        int res = 0;
        for (int s = 0; s < n; s++) {
            if (vis[s]) continue;
            int v = 0, degSum = 0;                  // vertices and sum of degrees in this component
            vector<int> st = {s}; vis[s] = true;
            while (!st.empty()) {
                int u = st.back(); st.pop_back();
                v++; degSum += adj[u].size();
                for (int w : adj[u]) if (!vis[w]) { vis[w] = true; st.push_back(w); }
            }
            if (degSum / 2 == v * (v - 1) / 2) res++;   // complete iff it has all C(v,2) edges
        }
        return res;
    }
};
// ---- tests ----
int brute(int n, vector<vector<int>>& e) {
    vector<vector<bool>> a(n, vector<bool>(n)); for (auto& x : e) a[x[0]][x[1]] = a[x[1]][x[0]] = true;
    vector<int> comp(n, -1); int c = 0;
    for (int i = 0; i < n; i++) if (comp[i] < 0) { queue<int> q; q.push(i); comp[i] = c;
        while (!q.empty()) { int u = q.front(); q.pop(); for (int w = 0; w < n; w++) if (a[u][w] && comp[w] < 0) { comp[w] = c; q.push(w); } } c++; }
    int r = 0;
    for (int k = 0; k < c; k++) { bool okk = true;
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) if (comp[i] == k && comp[j] == k && !a[i][j]) okk = false;
        r += okk; }
    return r;
}
int main() {
    Solution sol; bool ok = true;
    vector<vector<int>> e1 = {{0,1},{0,2},{1,2},{3,4}}, e2 = {{0,1},{0,2},{1,2},{3,4},{3,5}};
    ok &= sol.countCompleteComponents(6, e1) == 3;
    ok &= sol.countCompleteComponents(6, e2) == 1;
    mt19937 rng(34);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 8 + 1; vector<vector<int>> e;
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) if (rng() % 3 == 0) e.push_back({i, j});
        if (sol.countCompleteComponents(n, e) != brute(n, e)) ok = false;
    }
    puts(ok ? "OK 2685" : "FAIL 2685");
}
