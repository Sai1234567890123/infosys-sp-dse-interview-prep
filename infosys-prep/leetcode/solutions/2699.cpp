// LC 2699 Modify Graph Edge Weights
#include <bits/stdc++.h>
using namespace std;
class Solution {
    int n;
    vector<vector<long long>> w;                     // adjacency matrix, -1 = no usable edge
    long long dijkstra(int src, int dst) {           // O(n^2) Dijkstra, good for a dense graph
        vector<long long> d(n, LLONG_MAX);
        vector<bool> done(n, false);
        d[src] = 0;
        for (int it = 0; it < n; it++) {
            int u = -1;
            for (int v = 0; v < n; v++) if (!done[v] && d[v] != LLONG_MAX && (u < 0 || d[v] < d[u])) u = v;
            if (u < 0) break;
            done[u] = true;
            for (int v = 0; v < n; v++)
                if (w[u][v] >= 0 && d[u] + w[u][v] < d[v]) d[v] = d[u] + w[u][v];
        }
        return d[dst];
    }
public:
    vector<vector<int>> modifiedGraphEdges(int n, vector<vector<int>>& edges, int source, int destination, int target) {
        const int BIG = 2000000000;
        this->n = n;
        w.assign(n, vector<long long>(n, -1));
        for (auto& e : edges) if (e[2] != -1) w[e[0]][e[1]] = w[e[1]][e[0]] = e[2];
        long long d = dijkstra(source, destination);  // only the fixed edges
        if (d < target) return {};                    // already too short; we can only add paths
        bool done = (d == target);
        for (auto& e : edges) {
            if (e[2] != -1) continue;
            if (done) { e[2] = BIG; continue; }       // unused -1 edges: make them harmless
            e[2] = 1;                                 // switch this edge on at the smallest weight
            w[e[0]][e[1]] = w[e[1]][e[0]] = 1;
            d = dijkstra(source, destination);
            if (d <= target) {                        // stretch it so the shortest path is exactly target
                e[2] += target - d;
                w[e[0]][e[1]] = w[e[1]][e[0]] = e[2];
                done = true;
            }
        }
        if (!done) return {};
        return edges;
    }
};
// ---- tests ----
long long sp(int n, const vector<vector<int>>& edges, int s, int t, long long minusOneAs) {  // minusOneAs<0: drop
    vector<long long> d(n, LLONG_MAX / 4); d[s] = 0;
    for (int it = 0; it < n; it++) for (auto& e : edges) {
        long long ww = e[2] == -1 ? minusOneAs : e[2]; if (ww < 0) continue;
        d[e[1]] = min(d[e[1]], d[e[0]] + ww); d[e[0]] = min(d[e[0]], d[e[1]] + ww);
    }
    return d[t];
}
bool check(int n, vector<vector<int>> orig, int s, int t, int target, vector<vector<int>> res) {
    bool possible = sp(n, orig, s, t, 1) <= target && sp(n, orig, s, t, -1) >= target;
    if (res.empty()) return !possible;
    if (!possible || res.size() != orig.size()) return false;
    for (size_t i = 0; i < orig.size(); i++) {
        if (res[i][0] != orig[i][0] || res[i][1] != orig[i][1]) return false;
        if (orig[i][2] != -1 && res[i][2] != orig[i][2]) return false;
        if (orig[i][2] == -1 && (res[i][2] < 1 || res[i][2] > 2000000000)) return false;
    }
    return sp(n, res, s, t, 0) == target;
}
int main() {
    bool ok = true;
    { vector<vector<int>> e{{4,1,-1},{2,0,-1},{0,3,-1},{4,3,-1}}; auto o = e; ok &= check(5, o, 0, 1, 5, Solution().modifiedGraphEdges(5, e, 0, 1, 5)); }
    { vector<vector<int>> e{{0,1,-1},{0,2,5}}; auto r = Solution().modifiedGraphEdges(3, e, 0, 2, 6); ok &= r.empty(); }
    { vector<vector<int>> e{{1,0,4},{1,2,3},{2,3,5},{0,3,-1}}; auto o = e; ok &= check(4, o, 0, 2, 6, Solution().modifiedGraphEdges(4, e, 0, 2, 6)); }
    mt19937 rng(9);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 2 + rng() % 6;
        set<pair<int,int>> used; vector<vector<int>> e;
        for (int v = 1; v < n; v++) { int u = rng() % v; used.insert({u, v}); }   // spanning tree keeps it connected
        for (int extra = rng() % 6; extra > 0; extra--) { int u = rng() % n, v = rng() % n; if (u > v) swap(u, v); if (u != v) used.insert({u, v}); }
        for (auto [u, v] : used) e.push_back({u, v, rng() % 2 ? -1 : 1 + (int)(rng() % 10)});
        shuffle(e.begin(), e.end(), rng);
        int s = rng() % n, t = rng() % n; if (s == t) t = (s + 1) % n;
        int target = 1 + rng() % 30;
        auto o = e;
        if (!check(n, o, s, t, target, Solution().modifiedGraphEdges(n, e, s, t, target))) ok = false;
    }
    cout << (ok ? "OK 2699" : "FAIL 2699") << "\n";
}
