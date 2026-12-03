// LC 3600 Maximize Spanning Tree Stability with Upgrades
#include <bits/stdc++.h>
using namespace std;
class Solution {
    struct DSU {
        vector<int> p; int comps;
        DSU(int n) : p(n), comps(n) { iota(p.begin(), p.end(), 0); }
        int find(int x) { while (p[x] != x) x = p[x] = p[p[x]]; return x; }
        bool unite(int a, int b) {
            a = find(a); b = find(b);
            if (a == b) return false;
            p[a] = b; comps--; return true;
        }
    };
    // Can we build a spanning tree whose every edge has strength >= x?
    bool ok(int n, vector<vector<int>>& edges, int k, int x) {
        DSU d(n);
        for (auto& e : edges)                       // must edges are fixed, cannot be upgraded
            if (e[3] == 1) { if (e[2] < x) return false; d.unite(e[0], e[1]); }
        for (auto& e : edges)                       // free optional edges first
            if (e[3] == 0 && e[2] >= x) d.unite(e[0], e[1]);
        int used = 0;
        for (auto& e : edges)                       // then edges that reach x only after doubling
            if (e[3] == 0 && e[2] < x && 2 * e[2] >= x && d.unite(e[0], e[1])) used++;
        return d.comps == 1 && used <= k;
    }
public:
    int maxStability(int n, vector<vector<int>>& edges, int k) {
        DSU d(n);
        for (auto& e : edges)
            if (e[3] == 1 && !d.unite(e[0], e[1])) return -1;  // must edges contain a cycle
        for (auto& e : edges) d.unite(e[0], e[1]);
        if (d.comps != 1) return -1;                             // graph not connected
        int lo = 1, hi = 200000;                                 // ok(1) is always true here
        while (lo < hi) {
            int mid = (lo + hi + 1) / 2;
            if (ok(n, edges, k, mid)) lo = mid; else hi = mid - 1;
        }
        return lo;
    }
};
// ---- tests ----
int brute(int n, vector<vector<int>> edges, int k) {
    int m = edges.size(), best = -1;
    for (int mask = 0; mask < (1 << m); mask++) {
        if (__builtin_popcount(mask) != n - 1) continue;
        bool okm = true;
        for (int i = 0; i < m; i++) if (edges[i][3] == 1 && !(mask >> i & 1)) okm = false;
        if (!okm) continue;
        vector<int> p(n); iota(p.begin(), p.end(), 0);
        function<int(int)> f = [&](int x) { return p[x] == x ? x : p[x] = f(p[x]); };
        bool tree = true; int mn = INT_MAX; vector<int> opt;
        for (int i = 0; i < m; i++) if (mask >> i & 1) {
            int a = f(edges[i][0]), b = f(edges[i][1]);
            if (a == b) { tree = false; break; }
            p[a] = b;
            if (edges[i][3]) mn = min(mn, edges[i][2]); else opt.push_back(edges[i][2]);
        }
        if (!tree) continue;
        sort(opt.begin(), opt.end());
        for (int i = 0; i < (int)opt.size(); i++) mn = min(mn, i < k ? 2 * opt[i] : opt[i]);
        best = max(best, mn);
    }
    return best;
}
int main() {
    bool good = true;
    auto check = [&](int n, vector<vector<int>> e, int k, int exp) {
        int got = Solution().maxStability(n, e, k);
        if (got != exp) { good = false; printf("FAIL 3600 got %d exp %d\n", got, exp); }
    };
    check(3, {{0,1,2,1},{1,2,3,0}}, 1, 2);
    check(3, {{0,1,4,0},{1,2,3,0},{0,2,1,0}}, 2, 6);
    check(3, {{0,1,1,1},{1,2,1,1},{2,0,1,1}}, 0, -1);
    mt19937 rng(48);
    for (int t = 0; t < 500 && good; t++) {
        int n = 2 + rng() % 4;
        vector<pair<int,int>> pairs;
        for (int a = 0; a < n; a++) for (int b = a + 1; b < n; b++) pairs.push_back({a, b});
        shuffle(pairs.begin(), pairs.end(), rng);
        int m = 1 + rng() % min<int>(pairs.size(), 8);
        vector<vector<int>> e;
        for (int i = 0; i < m; i++) e.push_back({pairs[i].first, pairs[i].second, 1 + (int)(rng() % 10), rng() % 4 == 0 ? 1 : 0});
        int k = rng() % (n + 1);
        check(n, e, k, brute(n, e, k));
    }
    if (good) puts("OK 3600");
}
