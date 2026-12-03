// LC 2392 Build a Matrix With Conditions
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // Kahn's algorithm: returns an order of 1..k respecting every edge a -> b, or empty if there is a cycle
    vector<int> topo(int k, vector<vector<int>>& cond) {
        vector<vector<int>> g(k + 1);
        vector<int> indeg(k + 1, 0), order;
        for (auto& c : cond) { g[c[0]].push_back(c[1]); indeg[c[1]]++; }
        queue<int> q;
        for (int v = 1; v <= k; v++) if (indeg[v] == 0) q.push(v);
        while (!q.empty()) {
            int u = q.front(); q.pop(); order.push_back(u);
            for (int v : g[u]) if (--indeg[v] == 0) q.push(v);
        }
        if ((int)order.size() < k) return {};          // some nodes stuck on a cycle
        return order;
    }
public:
    vector<vector<int>> buildMatrix(int k, vector<vector<int>>& rowConditions, vector<vector<int>>& colConditions) {
        // rows and columns are independent: one topological order decides rows, another columns
        vector<int> ro = topo(k, rowConditions), co = topo(k, colConditions);
        if (ro.empty() || co.empty()) return {};
        vector<int> row(k + 1), col(k + 1);
        for (int i = 0; i < k; i++) { row[ro[i]] = i; col[co[i]] = i; }
        vector<vector<int>> mat(k, vector<int>(k, 0));
        for (int v = 1; v <= k; v++) mat[row[v]][col[v]] = v;
        return mat;
    }
};
// ---- tests ----
bool validMat(int k, const vector<vector<int>>& m, const vector<vector<int>>& rc, const vector<vector<int>>& cc) {
    if ((int)m.size() != k) return false;
    vector<int> r(k + 1, -1), c(k + 1, -1);
    for (int i = 0; i < k; i++) { if ((int)m[i].size() != k) return false; for (int j = 0; j < k; j++) { int v = m[i][j]; if (v == 0) continue; if (v < 1 || v > k || r[v] != -1) return false; r[v] = i; c[v] = j; } }
    for (int v = 1; v <= k; v++) if (r[v] < 0) return false;
    for (auto &x : rc) if (r[x[0]] >= r[x[1]]) return false;
    for (auto &x : cc) if (c[x[0]] >= c[x[1]]) return false;
    return true;
}
bool orderExists(int k, const vector<vector<int>>& cond) {
    vector<int> p(k); iota(p.begin(), p.end(), 1);
    do { vector<int> pos(k + 1); for (int i = 0; i < k; i++) pos[p[i]] = i; bool ok = true; for (auto &x : cond) if (pos[x[0]] >= pos[x[1]]) ok = false; if (ok) return true; } while (next_permutation(p.begin(), p.end()));
    return false;
}
bool check(int k, vector<vector<int>> rc, vector<vector<int>> cc) {
    auto m = Solution().buildMatrix(k, rc, cc);
    bool exists = orderExists(k, rc) && orderExists(k, cc);
    return exists ? validMat(k, m, rc, cc) : m.empty();
}
int main() {
    bool ok = true;
    ok &= check(3, {{1,2},{3,2}}, {{2,1},{3,2}});
    ok &= check(3, {{1,2},{2,3},{3,1},{2,3}}, {{2,1}});
    { vector<vector<int>> a{{1,2},{2,3},{3,1},{2,3}}, b{{2,1}}; ok &= Solution().buildMatrix(3, a, b).empty(); }
    mt19937 rng(113);
    for (int it = 0; it < 400 && ok; it++) {
        int k = 2 + rng() % 5; vector<vector<int>> rc, cc;
        int a = 1 + rng() % 6, b = 1 + rng() % 6;
        for (int i = 0; i < a; i++) { int x = 1 + rng() % k, y = 1 + rng() % k; if (x != y) rc.push_back({x, y}); }
        for (int i = 0; i < b; i++) { int x = 1 + rng() % k, y = 1 + rng() % k; if (x != y) cc.push_back({x, y}); }
        if (rc.empty() || cc.empty()) continue;
        if (!check(k, rc, cc)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 2392" : "FAIL 2392") << "\n";
}
