// LC 3620 Network Recovery Pathways
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int findMaxPathScore(vector<vector<int>>& edges, vector<bool>& online, long long k) {
        int n = online.size();
        vector<vector<pair<int,int>>> g(n);
        vector<int> indeg(n, 0), costs;
        for (auto& e : edges) {
            if (!online[e[0]] || !online[e[1]]) continue;   // offline nodes can't be used at all
            g[e[0]].push_back({e[1], e[2]}); indeg[e[1]]++; costs.push_back(e[2]);
        }
        // topological order of the DAG (Kahn)
        vector<int> order; queue<int> q;
        for (int i = 0; i < n; i++) if (!indeg[i]) q.push(i);
        while (!q.empty()) { int u = q.front(); q.pop(); order.push_back(u); for (auto [v, w] : g[u]) if (--indeg[v] == 0) q.push(v); }
        // can we reach n-1 with total cost <= k using only edges of cost >= x?
        auto feasible = [&](int x) {
            vector<long long> d(n, LLONG_MAX);
            d[0] = 0;
            for (int u : order) {
                if (d[u] == LLONG_MAX) continue;
                for (auto [v, w] : g[u]) if (w >= x && d[u] + w < d[v]) d[v] = d[u] + w;
            }
            return d[n - 1] <= k;
        };
        sort(costs.begin(), costs.end());
        costs.erase(unique(costs.begin(), costs.end()), costs.end());
        if (costs.empty() || !feasible(costs[0])) return -1;   // no valid path at all
        int lo = 0, hi = costs.size() - 1;                     // largest feasible threshold
        while (lo < hi) {
            int mid = (lo + hi + 1) / 2;
            if (feasible(costs[mid])) lo = mid; else hi = mid - 1;
        }
        return costs[lo];
    }
};
// ---- tests ----
int brute(int n, vector<vector<int>>& edges, vector<bool>& on, long long k) {
    vector<vector<pair<int,int>>> g(n); for (auto& e : edges) g[e[0]].push_back({e[1], e[2]});
    int best = -1;
    function<void(int,long long,int)> go = [&](int u, long long s, int mn) {
        if (!on[u] || s > k) return;
        if (u == n - 1) { best = max(best, mn); return; }
        for (auto [v, w] : g[u]) go(v, s + w, min(mn, w));
    };
    go(0, 0, INT_MAX);
    return best;
}
int main() {
    bool ok = true;
    { vector<vector<int>> e{{0,1,5},{1,3,10},{0,2,3},{2,3,4}}; vector<bool> on{true,true,true,true}; ok &= Solution().findMaxPathScore(e, on, 10) == 3; }
    { vector<vector<int>> e{{0,1,7},{1,4,5},{0,2,6},{2,3,6},{3,4,2},{2,4,6}}; vector<bool> on{true,true,true,false,true}; ok &= Solution().findMaxPathScore(e, on, 12) == 6; }
    if (!ok) cout << "FAIL 3620 examples\n";
    mt19937 rng(3620);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 2 + rng() % 6; vector<vector<int>> e;
        for (int u = 0; u < n; u++) for (int v = u + 1; v < n; v++) if (rng() % 2) e.push_back({u, v, (int)(rng() % 8)});
        vector<bool> on(n); for (int i = 0; i < n; i++) on[i] = rng() % 4 != 0; on[0] = on[n - 1] = true;
        long long k = rng() % 20;
        if (Solution().findMaxPathScore(e, on, k) != brute(n, e, on, k)) { ok = false; cout << "FAIL 3620 brute\n"; }
    }
    cout << (ok ? "OK 3620" : "FAIL 3620") << "\n";
}
