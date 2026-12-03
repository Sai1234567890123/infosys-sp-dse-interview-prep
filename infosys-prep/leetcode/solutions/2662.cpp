// LC 2662 Minimum Cost of a Path With Special Roads
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumCost(vector<int>& start, vector<int>& target, vector<vector<int>>& specialRoads) {
        int r = specialRoads.size();
        // nodes: 0..r-1 = end point of road i, r = start. Walking between any two points costs Manhattan distance.
        auto manh = [](long long x1, long long y1, long long x2, long long y2) { return llabs(x1 - x2) + llabs(y1 - y2); };
        vector<long long> px(r + 1), py(r + 1), dist(r + 1, LLONG_MAX);
        for (int i = 0; i < r; i++) { px[i] = specialRoads[i][2]; py[i] = specialRoads[i][3]; }
        px[r] = start[0]; py[r] = start[1];
        dist[r] = 0;
        vector<bool> done(r + 1, false);
        long long ans = manh(start[0], start[1], target[0], target[1]);   // walk directly
        for (int it = 0; it <= r; it++) {                // O(V^2) Dijkstra, graph is complete
            int u = -1;
            for (int v = 0; v <= r; v++) if (!done[v] && (u < 0 || dist[v] < dist[u])) u = v;
            done[u] = true;
            ans = min(ans, dist[u] + manh(px[u], py[u], target[0], target[1]));   // finish on foot
            for (int i = 0; i < r; i++) {                // walk to road i's start, then take road i
                auto& s = specialRoads[i];
                long long nd = dist[u] + manh(px[u], py[u], s[0], s[1]) + s[4];
                if (nd < dist[i]) dist[i] = nd;
            }
        }
        return (int)ans;
    }
};
// ---- tests ----
long long brute(vector<int> st, vector<int> tg, vector<vector<int>> roads) {   // Floyd-Warshall on all points
    vector<pair<long long,long long>> pts{{st[0], st[1]}, {tg[0], tg[1]}};
    for (auto& r : roads) { pts.push_back({r[0], r[1]}); pts.push_back({r[2], r[3]}); }
    int V = pts.size(); vector<vector<long long>> d(V, vector<long long>(V));
    for (int i = 0; i < V; i++) for (int j = 0; j < V; j++) d[i][j] = llabs(pts[i].first - pts[j].first) + llabs(pts[i].second - pts[j].second);
    for (size_t i = 0; i < roads.size(); i++) { int a = 2 + 2 * i, b = a + 1; d[a][b] = min(d[a][b], (long long)roads[i][4]); }
    for (int k = 0; k < V; k++) for (int i = 0; i < V; i++) for (int j = 0; j < V; j++) d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
    return d[0][1];
}
int main() {
    bool ok = true;
    { vector<int> s{1,1}, t{4,5}; vector<vector<int>> r{{1,2,3,3,2},{3,4,4,5,1}}; ok &= Solution().minimumCost(s, t, r) == 5; }
    { vector<int> s{3,2}, t{5,7}; vector<vector<int>> r{{5,7,3,2,1},{3,2,3,4,4},{3,3,5,5,5},{3,4,5,6,6}}; ok &= Solution().minimumCost(s, t, r) == 7; }
    { vector<int> s{1,1}, t{10,4}; vector<vector<int>> r{{4,2,1,1,3},{1,2,7,4,4},{10,3,6,1,2},{6,1,1,2,3}}; ok &= Solution().minimumCost(s, t, r) == 8; }
    mt19937 rng(25);
    for (int it = 0; it < 400 && ok; it++) {
        int sx = 1 + rng() % 10, sy = 1 + rng() % 10, tx = sx + rng() % 15, ty = sy + rng() % 15;
        vector<vector<int>> r(1 + rng() % 6);
        for (auto& x : r) x = {sx + (int)(rng() % (tx - sx + 1)), sy + (int)(rng() % (ty - sy + 1)), sx + (int)(rng() % (tx - sx + 1)), sy + (int)(rng() % (ty - sy + 1)), 1 + (int)(rng() % 12)};
        vector<int> s{sx, sy}, t{tx, ty};
        if (Solution().minimumCost(s, t, r) != brute(s, t, r)) ok = false;
    }
    cout << (ok ? "OK 2662" : "FAIL 2662") << "\n";
}
