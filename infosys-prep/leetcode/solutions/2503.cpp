// LC 2503 Maximum Number of Points From Grid Queries
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> maxPoints(vector<vector<int>>& grid, vector<int>& queries) {
        int m = grid.size(), n = grid[0].size(), k = queries.size();
        vector<int> idx(k);
        iota(idx.begin(), idx.end(), 0);
        sort(idx.begin(), idx.end(), [&](int a, int b) { return queries[a] < queries[b]; });
        // min-heap frontier: always expand the smallest-valued boundary cell first
        priority_queue<array<int, 3>, vector<array<int, 3>>, greater<>> pq;
        vector<vector<bool>> seen(m, vector<bool>(n, false));
        pq.push({grid[0][0], 0, 0});
        seen[0][0] = true;
        int dr[4] = {1, -1, 0, 0}, dc[4] = {0, 0, 1, -1};
        int count = 0;                                   // cells reachable so far
        vector<int> ans(k);
        for (int qi : idx) {                             // queries in increasing order reuse earlier work
            while (!pq.empty() && pq.top()[0] < queries[qi]) {
                auto [v, r, c] = pq.top(); pq.pop();
                count++;
                for (int d = 0; d < 4; d++) {
                    int nr = r + dr[d], nc = c + dc[d];
                    if (nr < 0 || nr >= m || nc < 0 || nc >= n || seen[nr][nc]) continue;
                    seen[nr][nc] = true;
                    pq.push({grid[nr][nc], nr, nc});
                }
            }
            ans[qi] = count;
        }
        return ans;
    }
};
// ---- tests ----
vector<int> brute(vector<vector<int>> g, vector<int> qs) {
    int m = g.size(), n = g[0].size(); vector<int> res;
    for (int q : qs) {
        if (g[0][0] >= q) { res.push_back(0); continue; }
        vector<vector<int>> vis(m, vector<int>(n, 0)); queue<pair<int,int>> Q; Q.push({0,0}); vis[0][0] = 1; int c = 0;
        while (!Q.empty()) { auto [r, cc] = Q.front(); Q.pop(); c++;
            int dr[4] = {1,-1,0,0}, dc[4] = {0,0,1,-1};
            for (int d = 0; d < 4; d++) { int nr = r + dr[d], nc = cc + dc[d]; if (nr >= 0 && nr < m && nc >= 0 && nc < n && !vis[nr][nc] && g[nr][nc] < q) { vis[nr][nc] = 1; Q.push({nr, nc}); } } }
        res.push_back(c);
    }
    return res;
}
int main() {
    bool ok = true;
    { vector<vector<int>> g{{1,2,3},{2,5,7},{3,5,1}}; vector<int> q{5,6,2}; ok &= Solution().maxPoints(g, q) == vector<int>({5,8,1}); }
    { vector<vector<int>> g{{5,2,1},{1,1,2}}; vector<int> q{3}; ok &= Solution().maxPoints(g, q) == vector<int>({0}); }
    mt19937 rng(16);
    for (int it = 0; it < 400 && ok; it++) {
        int m = 2 + rng() % 5, n = 2 + rng() % 5;
        vector<vector<int>> g(m, vector<int>(n)); for (auto& r : g) for (auto& x : r) x = 1 + rng() % 10;
        vector<int> q(1 + rng() % 6); for (auto& x : q) x = 1 + rng() % 12;
        if (Solution().maxPoints(g, q) != brute(g, q)) ok = false;
    }
    cout << (ok ? "OK 2503" : "FAIL 2503") << "\n";
}
