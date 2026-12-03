// LC 1334 Find the City With the Smallest Number of Neighbors at a Threshold Distance
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int findTheCity(int n, vector<vector<int>>& edges, int distanceThreshold) {
        const int INF = 1e9;
        vector<vector<int>> d(n, vector<int>(n, INF));
        for (int i = 0; i < n; i++) d[i][i] = 0;
        for (auto& e : edges) {                       // undirected edges
            d[e[0]][e[1]] = min(d[e[0]][e[1]], e[2]);
            d[e[1]][e[0]] = min(d[e[1]][e[0]], e[2]);
        }
        // Floyd-Warshall: allow k as an intermediate city
        for (int k = 0; k < n; k++)
            for (int i = 0; i < n; i++)
                for (int j = 0; j < n; j++)
                    if (d[i][k] < INF && d[k][j] < INF)
                        d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
        int best = -1, bestCnt = INT_MAX;
        for (int i = 0; i < n; i++) {
            int cnt = 0;
            for (int j = 0; j < n; j++) if (j != i && d[i][j] <= distanceThreshold) cnt++;
            if (cnt <= bestCnt) { bestCnt = cnt; best = i; }   // <= keeps the larger index on ties
        }
        return best;
    }
};
// ---- tests ----
int brute(int n, vector<vector<int>>& edges, int th) { // Dijkstra from each node
    vector<vector<pair<int,int>>> g(n);
    for (auto& e : edges) { g[e[0]].push_back({e[1], e[2]}); g[e[1]].push_back({e[0], e[2]}); }
    int best = -1, bc = INT_MAX;
    for (int s = 0; s < n; s++) {
        vector<long long> dist(n, LLONG_MAX); dist[s] = 0;
        priority_queue<pair<long long,int>, vector<pair<long long,int>>, greater<>> pq; pq.push({0, s});
        while (!pq.empty()) { auto [dd, u] = pq.top(); pq.pop(); if (dd > dist[u]) continue;
            for (auto [v, w] : g[u]) if (dd + w < dist[v]) { dist[v] = dd + w; pq.push({dist[v], v}); } }
        int c = 0; for (int j = 0; j < n; j++) if (j != s && dist[j] <= th) c++;
        if (c <= bc) { bc = c; best = s; }
    }
    return best;
}
int main() {
    bool ok = true;
    vector<vector<int>> e1 = {{0,1,3},{1,2,1},{1,3,4},{2,3,1}};
    vector<vector<int>> e2 = {{0,1,2},{0,4,8},{1,2,3},{1,4,2},{2,3,1},{3,4,1}};
    if (Solution().findTheCity(4, e1, 4) != 3) { ok = false; cout << "FAIL 1334 ex1\n"; }
    if (Solution().findTheCity(5, e2, 2) != 0) { ok = false; cout << "FAIL 1334 ex2\n"; }
    mt19937 rng(1);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 7 + 2; vector<vector<int>> e;
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) if (rng() % 2) e.push_back({i, j, (int)(rng() % 10 + 1)});
        if (e.empty()) e.push_back({0, 1, 1});
        int th = rng() % 15 + 1;
        if (Solution().findTheCity(n, e, th) != brute(n, e, th)) { ok = false; cout << "FAIL 1334 brute\n"; }
    }
    if (ok) cout << "OK 1334\n";
}
