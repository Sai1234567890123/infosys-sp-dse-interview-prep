// LC 2192 All Ancestors of a Node in a Directed Acyclic Graph
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<vector<int>> getAncestors(int n, vector<vector<int>>& edges) {
        vector<vector<int>> adj(n), ans(n);
        for (auto &e : edges) adj[e[0]].push_back(e[1]);
        // from each source s (in increasing order) mark everything it reaches; s is an ancestor of all of them,
        // and because s increases, every ans list is filled already sorted
        for (int s = 0; s < n; s++) {
            vector<bool> seen(n, false);
            vector<int> st{s};
            seen[s] = true;
            while (!st.empty()) {
                int u = st.back(); st.pop_back();
                for (int v : adj[u]) if (!seen[v]) {
                    seen[v] = true;
                    ans[v].push_back(s);
                    st.push_back(v);
                }
            }
        }
        return ans;
    }
};
// ---- tests ----
vector<vector<int>> brute(int n, vector<vector<int>> edges) {
    vector<vector<bool>> r(n, vector<bool>(n, false));          // transitive closure (Floyd-Warshall style)
    for (auto &e : edges) r[e[0]][e[1]] = true;
    for (int k = 0; k < n; k++) for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) if (r[i][k] && r[k][j]) r[i][j] = true;
    vector<vector<int>> ans(n);
    for (int v = 0; v < n; v++) for (int u = 0; u < n; u++) if (r[u][v]) ans[v].push_back(u);
    return ans;
}
int main() {
    bool ok = true;
    { vector<vector<int>> e{{0,3},{0,4},{1,3},{2,4},{2,7},{3,5},{3,6},{3,7},{4,6}};
      ok &= Solution().getAncestors(8, e) == vector<vector<int>>({{},{},{},{0,1},{0,2},{0,1,3},{0,1,2,3,4},{0,1,2,3}}); }
    { vector<vector<int>> e{{0,1},{0,2},{0,3},{0,4},{1,2},{1,3},{1,4},{2,3},{2,4},{3,4}};
      ok &= Solution().getAncestors(5, e) == vector<vector<int>>({{},{0},{0,1},{0,1,2},{0,1,2,3}}); }
    mt19937 rng(2192);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 8; vector<int> perm(n); iota(perm.begin(), perm.end(), 0); shuffle(perm.begin(), perm.end(), rng);
        vector<vector<int>> e;   // edges go forward in a random topological order -> acyclic
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) if (rng() % 3 == 0) e.push_back({perm[i], perm[j]});
        if (Solution().getAncestors(n, e) != brute(n, e)) { ok = false; cout << "FAIL 2192 brute\n"; }
    }
    cout << (ok ? "OK 2192" : "FAIL 2192") << "\n";
}
