// LC 3067 Count Pairs of Connectable Servers in a Weighted Tree Network
#include <bits/stdc++.h>
using namespace std;
class Solution {
    vector<vector<pair<int, int>>> g;
    int speed;
    // number of nodes in this branch whose distance from the centre is divisible by speed
    int countGood(int u, int parent, long long dist) {
        int c = (dist % speed == 0);
        for (auto [v, w] : g[u]) if (v != parent) c += countGood(v, u, dist + w);
        return c;
    }
public:
    vector<int> countPairsOfConnectableServers(vector<vector<int>>& edges, int signalSpeed) {
        int n = edges.size() + 1;
        g.assign(n, {}); speed = signalSpeed;
        for (auto &e : edges) { g[e[0]].push_back({e[1], e[2]}); g[e[1]].push_back({e[0], e[2]}); }
        vector<int> res(n, 0);
        for (int c = 0; c < n; c++) {
            // paths from c share no edge iff they leave c through different neighbours
            int seen = 0;                                  // good nodes in branches already processed
            for (auto [v, w] : g[c]) {
                int k = countGood(v, c, w);
                res[c] += seen * k;                        // pair each new good node with earlier branches
                seen += k;
            }
        }
        return res;
    }
};
// ---- tests ----
vector<int> brute(int n, const vector<vector<int>>& edges, int sp) {
    // path edge sets via parent pointers from every root
    vector<vector<array<int,3>>> g(n);
    for (size_t i = 0; i < edges.size(); i++) { auto &e = edges[i]; g[e[0]].push_back({e[1], e[2], (int)i}); g[e[1]].push_back({e[0], e[2], (int)i}); }
    vector<int> res(n, 0);
    for (int c = 0; c < n; c++) {
        vector<long long> dist(n, -1); vector<set<int>> path(n); dist[c] = 0;
        vector<int> st{c};
        while (!st.empty()) { int u = st.back(); st.pop_back();
            for (auto [v, w, id] : g[u]) if (dist[v] < 0) { dist[v] = dist[u] + w; path[v] = path[u]; path[v].insert(id); st.push_back(v); } }
        for (int a = 0; a < n; a++) for (int b = a + 1; b < n; b++) {
            if (a == c || b == c || dist[a] % sp || dist[b] % sp) continue;
            bool share = false; for (int id : path[a]) if (path[b].count(id)) share = true;
            if (!share) res[c]++;
        }
    }
    return res;
}
int main() {
    bool ok = true;
    { vector<vector<int>> e{{0,1,1},{1,2,5},{2,3,13},{3,4,9},{4,5,2}}; ok &= Solution().countPairsOfConnectableServers(e, 1) == vector<int>({0,4,6,6,4,0}); }
    { vector<vector<int>> e{{0,6,3},{6,5,3},{0,3,1},{3,2,7},{3,1,6},{3,4,2}}; ok &= Solution().countPairsOfConnectableServers(e, 3) == vector<int>({2,0,0,0,0,0,2}); }
    if (!ok) cout << "FAIL 3067 example\n";
    mt19937 rng(139);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 2 + rng() % 8, sp = 1 + rng() % 4; vector<vector<int>> e;
        for (int i = 1; i < n; i++) e.push_back({(int)(rng() % i), i, 1 + (int)(rng() % 6)});
        if (Solution().countPairsOfConnectableServers(e, sp) != brute(n, e, sp)) { ok = false; cout << "FAIL 3067 brute\n"; }
    }
    if (ok) cout << "OK 3067\n";
}
