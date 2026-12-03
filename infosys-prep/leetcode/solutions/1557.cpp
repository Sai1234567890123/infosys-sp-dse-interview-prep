// LC 1557 Minimum Number of Vertices to Reach All Nodes
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> findSmallestSetOfVertices(int n, vector<vector<int>>& edges) {
        // a vertex with no incoming edge can only be reached by starting there, so it must be chosen;
        // in a DAG every other vertex is reachable by walking edges backwards to such a source
        vector<bool> hasIn(n, false);
        for (auto& e : edges) hasIn[e[1]] = true;
        vector<int> res;
        for (int v = 0; v < n; v++) if (!hasIn[v]) res.push_back(v);
        return res;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](int n, vector<vector<int>> e, vector<int> exp) { auto r = Solution().findSmallestSetOfVertices(n, e); sort(r.begin(), r.end()); sort(exp.begin(), exp.end()); if (r != exp) { ok = false; puts("FAIL 1557"); } };
    chk(6, {{0,1},{0,2},{2,5},{3,4},{4,2}}, {0,3}); chk(5, {{0,1},{2,1},{3,1},{1,4},{2,4}}, {0,2,3});
    mt19937 rng(29);
    for (int t = 0; t < 300; t++) {   // brute: smallest subset whose reach covers all nodes
        int n = rng() % 7 + 2; vector<int> perm(n); iota(perm.begin(), perm.end(), 0); shuffle(perm.begin(), perm.end(), rng);
        vector<vector<int>> e; for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) if (rng() % 3 == 0) e.push_back({perm[i], perm[j]});
        if (e.empty()) e.push_back({perm[0], perm[1]});
        vector<int> best; int bs = 99;
        for (int m = 1; m < (1 << n); m++) { if (__builtin_popcount(m) >= bs) continue;
            vector<int> seen(n, 0); vector<int> st; for (int i = 0; i < n; i++) if (m >> i & 1) { seen[i] = 1; st.push_back(i); }
            while (!st.empty()) { int u = st.back(); st.pop_back(); for (auto& x : e) if (x[0] == u && !seen[x[1]]) { seen[x[1]] = 1; st.push_back(x[1]); } }
            if (count(seen.begin(), seen.end(), 1) == n) { bs = __builtin_popcount(m); best.clear(); for (int i = 0; i < n; i++) if (m >> i & 1) best.push_back(i); } }
        chk(n, e, best);
    }
    if (ok) puts("OK 1557");
}
