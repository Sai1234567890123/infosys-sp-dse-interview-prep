// LC 1627 Graph Connectivity With Threshold
#include <bits/stdc++.h>
using namespace std;
class Solution {
    vector<int> parent;
    int find(int x) { return parent[x] == x ? x : parent[x] = find(parent[x]); }   // path compression
public:
    vector<bool> areConnected(int n, int threshold, vector<vector<int>>& queries) {
        parent.resize(n + 1);
        iota(parent.begin(), parent.end(), 0);
        // every z > threshold connects all of its multiples z, 2z, 3z, ...
        for (int z = threshold + 1; z <= n; z++)
            for (int m = 2 * z; m <= n; m += z)
                parent[find(m)] = find(z);
        vector<bool> ans;
        for (auto& q : queries) ans.push_back(find(q[0]) == find(q[1]));
        return ans;
    }
};
// ---- tests ----
vector<bool> brute(int n, int th, vector<vector<int>>& qs) {
    vector<vector<int>> g(n + 1);
    for (int x = 1; x <= n; x++) for (int y = x + 1; y <= n; y++) if (__gcd(x, y) > th) { g[x].push_back(y); g[y].push_back(x); }
    vector<int> comp(n + 1, -1);
    for (int s = 1; s <= n; s++) if (comp[s] < 0) { vector<int> st = {s}; comp[s] = s; while (!st.empty()) { int u = st.back(); st.pop_back(); for (int v : g[u]) if (comp[v] < 0) { comp[v] = s; st.push_back(v); } } }
    vector<bool> r; for (auto& q : qs) r.push_back(comp[q[0]] == comp[q[1]]); return r;
}
int main() {
    bool ok = true;
    vector<vector<int>> q1 = {{1,4},{2,5},{3,6}}, q2 = {{4,5},{3,4},{3,2},{2,6},{1,3}}, q3 = {{4,5},{4,5},{3,2},{2,3},{3,4}};
    if (Solution().areConnected(6, 2, q1) != vector<bool>{false,false,true}) { ok = false; cout << "FAIL 1627 ex1\n"; }
    if (Solution().areConnected(6, 0, q2) != vector<bool>(5, true)) { ok = false; cout << "FAIL 1627 ex2\n"; }
    if (Solution().areConnected(5, 1, q3) != vector<bool>(5, false)) { ok = false; cout << "FAIL 1627 ex3\n"; }
    mt19937 rng(1627);
    for (int it = 0; it < 300 && ok; it++) {
        int n = rng() % 30 + 2, th = rng() % (n + 1); vector<vector<int>> qs;
        for (int i = 0; i < 20; i++) { int a = rng() % n + 1, b = rng() % n + 1; if (a != b) qs.push_back({a, b}); }
        if (Solution().areConnected(n, th, qs) != brute(n, th, qs)) { ok = false; cout << "FAIL 1627 brute\n"; }
    }
    if (ok) cout << "OK 1627\n";
}
