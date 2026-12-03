// LC 2867 Count Valid Paths in a Tree
#include <bits/stdc++.h>
using namespace std;
class Solution {
    vector<int> par, sz;
    int find(int x) { while (par[x] != x) x = par[x] = par[par[x]]; return x; }
public:
    long long countPaths(int n, vector<vector<int>>& edges) {
        vector<char> comp(n + 1, 0); comp[1] = 1;            // comp[x] = 1 if x is not prime
        for (int i = 2; (long long)i * i <= n; i++) if (!comp[i]) for (int j = i * i; j <= n; j += i) comp[j] = 1;
        par.resize(n + 1); sz.assign(n + 1, 1);
        iota(par.begin(), par.end(), 0);
        for (auto& e : edges)                                // join non-prime nodes into components
            if (comp[e[0]] && comp[e[1]]) {
                int a = find(e[0]), b = find(e[1]);
                if (a != b) { if (sz[a] < sz[b]) swap(a, b); par[b] = a; sz[a] += sz[b]; }
            }
        vector<vector<int>> adj(n + 1);
        for (auto& e : edges) { adj[e[0]].push_back(e[1]); adj[e[1]].push_back(e[0]); }
        long long ans = 0;
        for (int p = 2; p <= n; p++) {
            if (comp[p]) continue;                           // centre every path on its single prime p
            long long seen = 0;                              // non-prime nodes reachable so far (in earlier branches)
            for (int v : adj[p]) {
                if (!comp[v]) continue;
                long long s = sz[find(v)];
                ans += s + seen * s;                         // paths p->branch, and branch <-> earlier branches
                seen += s;
            }
        }
        return ans;
    }
};
// ---- tests ----
long long brute(int n, vector<vector<int>>& edges) {
    vector<vector<int>> adj(n + 1); for (auto &e : edges) { adj[e[0]].push_back(e[1]); adj[e[1]].push_back(e[0]); }
    auto isp = [](int x) { if (x < 2) return false; for (int d = 2; d * d <= x; d++) if (x % d == 0) return false; return true; };
    long long c = 0;
    for (int a = 1; a <= n; a++) {   // dfs from a, count primes along the path
        vector<int> pc(n + 1, -1); vector<int> st{a}; pc[a] = isp(a);
        while (!st.empty()) { int u = st.back(); st.pop_back(); for (int v : adj[u]) if (pc[v] < 0) { pc[v] = pc[u] + isp(v); st.push_back(v); } }
        for (int b = a + 1; b <= n; b++) if (pc[b] == 1) c++;
    }
    return c;
}
int main() {
    bool ok = true;
    { vector<vector<int>> e{{1,2},{1,3},{2,4},{2,5}}; ok &= Solution().countPaths(5, e) == 4; }
    { vector<vector<int>> e{{1,2},{1,3},{2,4},{3,5},{3,6}}; ok &= Solution().countPaths(6, e) == 6; }
    if (!ok) { cout << "FAIL 2867 examples\n"; return 0; }
    mt19937 rng(13);
    for (int it = 0; it < 400; it++) {
        int n = 1 + rng() % 25; vector<int> perm(n); iota(perm.begin(), perm.end(), 1); shuffle(perm.begin(), perm.end(), rng);
        vector<vector<int>> e; for (int i = 1; i < n; i++) e.push_back({perm[i], perm[rng() % i]});
        if (Solution().countPaths(n, e) != brute(n, e)) { cout << "FAIL 2867 brute\n"; return 0; }
    }
    cout << "OK 2867\n";
}
