// LC 3372 Maximize the Number of Target Nodes After Connecting Trees I
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // for every node, how many nodes lie within distance d (BFS from each node)
    vector<int> countWithin(vector<vector<int>>& edges, int d) {
        int n = edges.size() + 1;
        vector<vector<int>> adj(n);
        for (auto& e : edges) { adj[e[0]].push_back(e[1]); adj[e[1]].push_back(e[0]); }
        vector<int> res(n, 0);
        if (d < 0) return res;                    // k = 0: nothing in the other tree is reachable
        vector<int> dist(n);
        for (int s = 0; s < n; s++) {
            fill(dist.begin(), dist.end(), -1);
            queue<int> q; q.push(s); dist[s] = 0;
            int cnt = 0;
            while (!q.empty()) {
                int u = q.front(); q.pop(); cnt++;
                if (dist[u] == d) continue;       // do not expand past distance d
                for (int v : adj[u]) if (dist[v] < 0) { dist[v] = dist[u] + 1; q.push(v); }
            }
            res[s] = cnt;
        }
        return res;
    }
public:
    vector<int> maxTargetNodes(vector<vector<int>>& edges1, vector<vector<int>>& edges2, int k) {
        vector<int> a = countWithin(edges1, k);          // own tree: distance <= k
        vector<int> b = countWithin(edges2, k - 1);      // other tree: the new edge uses 1 step
        int bestB = *max_element(b.begin(), b.end());    // connect to the best node of tree 2
        for (int& x : a) x += bestB;
        return a;
    }
};
// ---- tests ----
vector<int> brute(vector<vector<int>> e1, vector<vector<int>> e2, int k) {
    int n = e1.size() + 1, m = e2.size() + 1, N = n + m; const int INF = 1e9;
    vector<int> res(n, 0);
    for (int i = 0; i < n; i++) for (int j = 0; j < m; j++) {      // try every connecting edge (i, j)
        vector<vector<int>> d(N, vector<int>(N, INF));
        for (int x = 0; x < N; x++) d[x][x] = 0;
        for (auto& e : e1) d[e[0]][e[1]] = d[e[1]][e[0]] = 1;
        for (auto& e : e2) d[n + e[0]][n + e[1]] = d[n + e[1]][n + e[0]] = 1;
        d[i][n + j] = d[n + j][i] = 1;
        for (int t = 0; t < N; t++) for (int x = 0; x < N; x++) for (int y = 0; y < N; y++) d[x][y] = min(d[x][y], d[x][t] + d[t][y]);
        int c = 0; for (int y = 0; y < N; y++) if (d[i][y] <= k) c++;
        res[i] = max(res[i], c);
    }
    return res;
}
vector<vector<int>> randTree(int n, mt19937& rng) { vector<vector<int>> e; for (int i = 1; i < n; i++) e.push_back({(int)(rng() % i), i}); return e; }
int main() {
    bool ok = true;
    { vector<vector<int>> e1{{0,1},{0,2},{2,3},{2,4}}, e2{{0,1},{0,2},{0,3},{2,7},{1,4},{4,5},{4,6}};
      ok &= Solution().maxTargetNodes(e1, e2, 2) == vector<int>({9,7,9,8,8}); }
    { vector<vector<int>> e1{{0,1},{0,2},{0,3},{0,4}}, e2{{0,1},{1,2},{2,3}};
      ok &= Solution().maxTargetNodes(e1, e2, 1) == vector<int>({6,3,3,3,3}); }
    mt19937 rng(41);
    for (int it = 0; it < 150 && ok; it++) {
        int n = 2 + rng() % 5, m = 2 + rng() % 5, k = rng() % 5;
        auto e1 = randTree(n, rng), e2 = randTree(m, rng);
        if (Solution().maxTargetNodes(e1, e2, k) != brute(e1, e2, k)) ok = false;
    }
    cout << (ok ? "OK 3372" : "FAIL 3372") << "\n";
}
