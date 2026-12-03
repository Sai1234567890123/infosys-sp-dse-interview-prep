// LC 3203 Find Minimum Diameter After Merging Two Trees
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // BFS from src; returns {farthest node, its distance}
    pair<int,int> bfs(const vector<vector<int>>& g, int src) {
        vector<int> dist(g.size(), -1);
        queue<int> q; q.push(src); dist[src] = 0;
        int far = src;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            if (dist[u] > dist[far]) far = u;
            for (int v : g[u]) if (dist[v] < 0) { dist[v] = dist[u] + 1; q.push(v); }
        }
        return {far, dist[far]};
    }
    int diameter(const vector<vector<int>>& edges) {
        int n = edges.size() + 1;
        vector<vector<int>> g(n);
        for (auto& e : edges) { g[e[0]].push_back(e[1]); g[e[1]].push_back(e[0]); }
        int a = bfs(g, 0).first;          // farthest from any node is a diameter end
        return bfs(g, a).second;          // farthest from that end = diameter
    }
public:
    int minimumDiameterAfterMerge(vector<vector<int>>& edges1, vector<vector<int>>& edges2) {
        int d1 = diameter(edges1), d2 = diameter(edges2);
        // join the two centers: radius = ceil(d/2)
        int through = (d1 + 1) / 2 + (d2 + 1) / 2 + 1;
        return max({d1, d2, through});
    }
};
// ---- tests ----
int bruteDiam(int n, const vector<vector<int>>& g) {
    int best = 0;
    for (int s = 0; s < n; s++) {
        vector<int> d(n, -1); queue<int> q; q.push(s); d[s] = 0;
        while (!q.empty()) { int u = q.front(); q.pop(); best = max(best, d[u]); for (int v : g[u]) if (d[v] < 0) { d[v] = d[u] + 1; q.push(v); } }
    }
    return best;
}
int brute(const vector<vector<int>>& e1, const vector<vector<int>>& e2) {
    int n = e1.size() + 1, m = e2.size() + 1, best = INT_MAX;
    for (int a = 0; a < n; a++) for (int b = 0; b < m; b++) {
        vector<vector<int>> g(n + m);
        for (auto& e : e1) { g[e[0]].push_back(e[1]); g[e[1]].push_back(e[0]); }
        for (auto& e : e2) { g[n + e[0]].push_back(n + e[1]); g[n + e[1]].push_back(n + e[0]); }
        g[a].push_back(n + b); g[n + b].push_back(a);
        best = min(best, bruteDiam(n + m, g));
    }
    return best;
}
vector<vector<int>> randTree(int n, mt19937& rng) {
    vector<vector<int>> e;
    for (int i = 1; i < n; i++) e.push_back({(int)(rng() % i), i});
    return e;
}
int main() {
    bool ok = true;
    {
        vector<vector<int>> a = {{0,1},{0,2},{0,3}}, b = {{0,1}};
        int got = Solution().minimumDiameterAfterMerge(a, b);
        if (got != 3) { ok = false; cout << "FAIL 3203 ex1 got " << got << "\n"; }
    }
    {
        vector<vector<int>> a = {{0,1},{0,2},{0,3},{2,4},{2,5},{3,6},{2,7}}, b = a;
        int got = Solution().minimumDiameterAfterMerge(a, b);
        if (got != 5) { ok = false; cout << "FAIL 3203 ex2 got " << got << "\n"; }
    }
    mt19937 rng(3203);
    for (int t = 0; t < 300 && ok; t++) {
        auto a = randTree(rng() % 8 + 1, rng), b = randTree(rng() % 8 + 1, rng);
        int x = Solution().minimumDiameterAfterMerge(a, b), y = brute(a, b);
        if (x != y) { ok = false; cout << "FAIL 3203 random got " << x << " exp " << y << "\n"; }
    }
    if (ok) cout << "OK 3203\n";
}
