// LC 2359 Find Closest Node to Given Two Nodes
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // each node has at most one out-edge, so "BFS" is just following the chain until a repeat or -1
    vector<int> distFrom(const vector<int>& edges, int start) {
        vector<int> dist(edges.size(), -1);
        int d = 0;
        for (int u = start; u != -1 && dist[u] == -1; u = edges[u]) dist[u] = d++;
        return dist;
    }
public:
    int closestMeetingNode(vector<int>& edges, int node1, int node2) {
        vector<int> d1 = distFrom(edges, node1), d2 = distFrom(edges, node2);
        int best = -1, bestDist = INT_MAX;
        for (int v = 0; v < (int)edges.size(); v++) {       // increasing v handles ties
            if (d1[v] == -1 || d2[v] == -1) continue;       // must be reachable from both
            int m = max(d1[v], d2[v]);
            if (m < bestDist) { bestDist = m; best = v; }
        }
        return best;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<int> e{2,2,3,-1}; ok &= Solution().closestMeetingNode(e, 0, 1) == 2; }
    { vector<int> e{1,2,-1}; ok &= Solution().closestMeetingNode(e, 0, 2) == 2; }
    mt19937 rng(83);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 2 + rng() % 8; vector<int> e(n);
        for (int i = 0; i < n; i++) { do { e[i] = (int)(rng() % (n + 1)) - 1; } while (e[i] == i); }
        int a = rng() % n, b = rng() % n;
        // brute: Floyd-Warshall shortest paths
        vector<vector<int>> D(n, vector<int>(n, 1e9));
        for (int i = 0; i < n; i++) { D[i][i] = 0; if (e[i] != -1) D[i][e[i]] = 1; }
        for (int k = 0; k < n; k++) for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) D[i][j] = min(D[i][j], D[i][k] + D[k][j]);
        int want = -1, wd = 1e9;
        for (int v = 0; v < n; v++) if (D[a][v] < 1e9 && D[b][v] < 1e9 && max(D[a][v], D[b][v]) < wd) { wd = max(D[a][v], D[b][v]); want = v; }
        if (Solution().closestMeetingNode(e, a, b) != want) ok = false;
    }
    cout << (ok ? "OK 2359" : "FAIL 2359") << "\n";
}
