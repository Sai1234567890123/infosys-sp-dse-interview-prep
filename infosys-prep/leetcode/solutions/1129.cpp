// LC 1129 Shortest Path with Alternating Colors
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> shortestAlternatingPaths(int n, vector<vector<int>>& redEdges, vector<vector<int>>& blueEdges) {
        vector<vector<int>> adj[2];                       // adj[0] = red, adj[1] = blue
        adj[0].assign(n, {}); adj[1].assign(n, {});
        for (auto &e : redEdges) adj[0][e[0]].push_back(e[1]);
        for (auto &e : blueEdges) adj[1][e[0]].push_back(e[1]);
        // state (node, color of the last edge used); BFS gives shortest lengths
        vector<array<int, 2>> dist(n, {-1, -1});
        queue<pair<int, int>> q;
        dist[0] = {0, 0};
        q.push({0, 0}); q.push({0, 1});                   // start may use either color first
        while (!q.empty()) {
            auto [u, c] = q.front(); q.pop();
            int nc = 1 - c;                               // next edge must have the other color
            for (int v : adj[nc][u])
                if (dist[v][nc] == -1) { dist[v][nc] = dist[u][c] + 1; q.push({v, nc}); }
        }
        vector<int> ans(n);
        for (int i = 0; i < n; i++) {
            int a = dist[i][0], b = dist[i][1];
            ans[i] = (a == -1) ? b : (b == -1 ? a : min(a, b));
        }
        return ans;
    }
};
// ---- tests ----
vector<int> brute(int n, vector<vector<int>> R, vector<vector<int>> B) {
    // reach[c][v] = can stand at v after the current number of steps with last color c
    vector<int> ans(n, -1); ans[0] = 0;
    vector<array<bool, 2>> cur(n, {false, false}); cur[0] = {true, true};
    for (int step = 1; step <= 2 * n + 2; step++) {
        vector<array<bool, 2>> nxt(n, {false, false});
        for (auto &e : R) if (cur[e[0]][1]) nxt[e[1]][0] = true;
        for (auto &e : B) if (cur[e[0]][0]) nxt[e[1]][1] = true;
        for (int v = 0; v < n; v++) if ((nxt[v][0] || nxt[v][1]) && ans[v] == -1) ans[v] = step;
        cur = nxt;
    }
    return ans;
}
int main() {
    bool ok = true;
    { vector<vector<int>> r{{0,1},{1,2}}, b{}; ok &= Solution().shortestAlternatingPaths(3, r, b) == vector<int>({0,1,-1}); }
    { vector<vector<int>> r{{0,1}}, b{{2,1}}; ok &= Solution().shortestAlternatingPaths(3, r, b) == vector<int>({0,1,-1}); }
    mt19937 rng(1129);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 7; vector<vector<int>> r, b;
        int er = rng() % 10, eb = rng() % 10;
        for (int i = 0; i < er; i++) r.push_back({(int)(rng() % n), (int)(rng() % n)});
        for (int i = 0; i < eb; i++) b.push_back({(int)(rng() % n), (int)(rng() % n)});
        if (Solution().shortestAlternatingPaths(n, r, b) != brute(n, r, b)) { ok = false; cout << "FAIL 1129 brute\n"; }
    }
    cout << (ok ? "OK 1129" : "FAIL 1129") << "\n";
}
