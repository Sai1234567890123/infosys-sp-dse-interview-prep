// LC 2076 Process Restricted Friend Requests
#include <bits/stdc++.h>
using namespace std;
class Solution {
    vector<int> par;
    int find(int x) { return par[x] == x ? x : par[x] = find(par[x]); }
public:
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
        par.resize(n); iota(par.begin(), par.end(), 0);
        vector<bool> res;
        for (auto& rq : requests) {
            int a = find(rq[0]), b = find(rq[1]);
            bool ok = true;
            if (a != b) {
                // merging groups a and b is forbidden if some restricted pair sits one in each group
                for (auto& r : restrictions) {
                    int x = find(r[0]), y = find(r[1]);
                    if ((x == a && y == b) || (x == b && y == a)) { ok = false; break; }
                }
                if (ok) par[a] = b;
            }
            res.push_back(ok);
        }
        return res;
    }
};
// ---- tests ----
vector<bool> brute(int n, const vector<vector<int>>& rs, const vector<vector<int>>& rq) {
    vector<vector<int>> g(n); vector<bool> out;
    auto comp = [&](int s) { vector<int> c(n, 0); vector<int> st{s}; c[s] = 1; while (!st.empty()) { int u = st.back(); st.pop_back(); for (int v : g[u]) if (!c[v]) { c[v] = 1; st.push_back(v); } } return c; };
    for (auto& q : rq) {
        g[q[0]].push_back(q[1]); g[q[1]].push_back(q[0]);
        bool ok = true;
        for (auto& r : rs) { auto c = comp(r[0]); if (c[r[1]]) ok = false; }
        if (!ok) { g[q[0]].pop_back(); g[q[1]].pop_back(); }
        out.push_back(ok);
    }
    return out;
}
int main() {
    bool ok = true;
    { vector<vector<int>> r{{0,1}}, q{{0,2},{2,1}}; ok &= Solution().friendRequests(3, r, q) == vector<bool>{true,false}; }
    { vector<vector<int>> r{{0,1}}, q{{1,2},{0,2}}; ok &= Solution().friendRequests(3, r, q) == vector<bool>{true,false}; }
    { vector<vector<int>> r{{0,1},{1,2},{2,3}}, q{{0,4},{1,2},{3,1},{3,4}}; ok &= Solution().friendRequests(5, r, q) == vector<bool>{true,false,true,false}; }
    if (!ok) { cout << "FAIL 2076 examples\n"; return 0; }
    mt19937 rng(79);
    for (int it = 0; it < 500; it++) {
        int n = 2 + rng() % 7; vector<vector<int>> r, q;
        int R = rng() % 4, Q = 1 + rng() % 8;
        for (int i = 0; i < R; i++) { int x = rng() % n, y = rng() % n; if (x != y) r.push_back({x, y}); }
        for (int i = 0; i < Q; i++) { int x = rng() % n, y = rng() % n; if (x != y) q.push_back({x, y}); }
        if (q.empty()) continue;
        if (Solution().friendRequests(n, r, q) != brute(n, r, q)) { ok = false; break; }
    }
    cout << (ok ? "OK 2076" : "FAIL 2076 brute") << "\n";
}
