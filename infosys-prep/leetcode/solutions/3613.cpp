// LC 3613 Minimize Maximum Component Cost
#include <bits/stdc++.h>
using namespace std;
class Solution {
    vector<int> par;
    int find(int x) { return par[x] == x ? x : par[x] = find(par[x]); }
public:
    int minCost(int n, vector<vector<int>>& edges, int k) {
        if (n <= k) return 0;                       // keep no edges at all
        par.resize(n);
        iota(par.begin(), par.end(), 0);
        sort(edges.begin(), edges.end(),
             [](const vector<int>& a, const vector<int>& b) { return a[2] < b[2]; });
        int comps = n;
        for (auto& e : edges) {                     // Kruskal: cheapest edges first
            int a = find(e[0]), b = find(e[1]);
            if (a == b) continue;
            par[a] = b;
            if (--comps <= k) return e[2];          // this edge is the bottleneck
        }
        return 0;
    }
};
// ---- tests ----
int brute(int n, vector<vector<int>> edges, int k) {
    int m = edges.size(), best = INT_MAX;
    for (int mask = 0; mask < (1 << m); mask++) {
        vector<int> p(n); iota(p.begin(), p.end(), 0);
        function<int(int)> f = [&](int x) { return p[x] == x ? x : p[x] = f(p[x]); };
        int comps = n, mx = 0;
        for (int i = 0; i < m; i++) if (mask >> i & 1) {
            mx = max(mx, edges[i][2]);
            int a = f(edges[i][0]), b = f(edges[i][1]);
            if (a != b) { p[a] = b; comps--; }
        }
        if (comps <= k) best = min(best, mx);
    }
    return best;
}
int main() {
    bool ok = true;
    {
        vector<vector<int>> e = {{0,1,4},{1,2,3},{1,3,2},{3,4,6}};
        int got = Solution().minCost(5, e, 2);
        if (got != 4) { ok = false; cout << "FAIL 3613 ex1 got " << got << "\n"; }
    }
    {
        vector<vector<int>> e = {{0,1,5},{1,2,5},{2,3,5}};
        int got = Solution().minCost(4, e, 1);
        if (got != 5) { ok = false; cout << "FAIL 3613 ex2 got " << got << "\n"; }
    }
    mt19937 rng(3613);
    for (int t = 0; t < 400 && ok; t++) {
        int n = rng() % 6 + 1;
        vector<vector<int>> e;
        for (int i = 1; i < n; i++) e.push_back({(int)(rng() % i), i, (int)(rng() % 9 + 1)});  // spanning tree => connected
        int extra = rng() % 4;
        for (int i = 0; i < extra && n > 1; i++) e.push_back({(int)(rng() % n), (int)(rng() % n), (int)(rng() % 9 + 1)});
        int k = rng() % n + 1;
        int b = brute(n, e, k);
        int a = Solution().minCost(n, e, k);
        if (a != b) { ok = false; cout << "FAIL 3613 random got " << a << " exp " << b << "\n"; }
    }
    if (ok) cout << "OK 3613\n";
}
