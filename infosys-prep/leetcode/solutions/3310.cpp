// LC 3310 Remove Methods From Project
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> remainingMethods(int n, int k, vector<vector<int>>& invocations) {
        vector<vector<int>> adj(n);
        for (auto& e : invocations) adj[e[0]].push_back(e[1]);
        // 1. mark everything reachable from k (the suspicious group)
        vector<bool> sus(n, false);
        vector<int> st{k};
        sus[k] = true;
        while (!st.empty()) {
            int u = st.back(); st.pop_back();
            for (int v : adj[u]) if (!sus[v]) { sus[v] = true; st.push_back(v); }
        }
        // 2. if any outside method calls into the group, nothing can be removed
        for (auto& e : invocations)
            if (!sus[e[0]] && sus[e[1]]) {
                vector<int> all(n);
                iota(all.begin(), all.end(), 0);
                return all;
            }
        // 3. otherwise remove the whole group
        vector<int> rest;
        for (int i = 0; i < n; i++) if (!sus[i]) rest.push_back(i);
        return rest;
    }
};
// ---- tests ----
vector<int> sorted(vector<int> v) { sort(v.begin(), v.end()); return v; }
int main() {
    bool ok = true;
    { vector<vector<int>> e{{1,2},{0,1},{3,2}}; ok &= sorted(Solution().remainingMethods(4, 1, e)) == vector<int>({0,1,2,3}); }
    { vector<vector<int>> e{{1,2},{0,2},{0,1},{3,4}}; ok &= sorted(Solution().remainingMethods(5, 0, e)) == vector<int>({3,4}); }
    { vector<vector<int>> e{{1,2},{0,1},{2,0}}; ok &= sorted(Solution().remainingMethods(3, 2, e)).empty(); }
    mt19937 rng(97);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 8, k = rng() % n; set<pair<int, int>> es;
        int m = rng() % (2 * n + 1);
        for (int t = 0; t < m; t++) { int a = rng() % n, b = rng() % n; if (a != b) es.insert({a, b}); }
        vector<vector<int>> e; for (auto [a, b] : es) e.push_back({a, b});
        // brute: transitive closure by Floyd-Warshall
        vector<vector<int>> R(n, vector<int>(n, 0)); for (int i = 0; i < n; i++) R[i][i] = 1; for (auto [a, b] : es) R[a][b] = 1;
        for (int x = 0; x < n; x++) for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) if (R[i][x] && R[x][j]) R[i][j] = 1;
        bool blocked = false; for (auto [a, b] : es) if (!R[k][a] && R[k][b]) blocked = true;
        vector<int> want; for (int i = 0; i < n; i++) if (blocked || !R[k][i]) want.push_back(i);
        if (sorted(Solution().remainingMethods(n, k, e)) != want) ok = false;
    }
    cout << (ok ? "OK 3310" : "FAIL 3310") << "\n";
}
