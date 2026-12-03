// LC 2617 Minimum Number of Visited Cells in a Grid
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumVisitedCells(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size();
        typedef pair<int,int> P;                              // (cells visited, farthest index it can reach)
        // rowPQ[i]: cells already processed in row i; colPQ[j]: cells already processed in column j.
        vector<priority_queue<P, vector<P>, greater<P>>> rowPQ(m), colPQ(n);
        int d = 0;
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++) {
                if (i == 0 && j == 0) d = 1;
                else {
                    d = INT_MAX;
                    auto &rq = rowPQ[i];
                    while (!rq.empty() && rq.top().second < j) rq.pop();     // can't reach column j (or anything later)
                    if (!rq.empty()) d = rq.top().first + 1;
                    auto &cq = colPQ[j];
                    while (!cq.empty() && cq.top().second < i) cq.pop();     // can't reach row i
                    if (!cq.empty()) d = min(d, cq.top().first + 1);
                }
                if (d != INT_MAX && grid[i][j] > 0) {                        // only reachable cells can jump onward
                    rowPQ[i].push({d, j + grid[i][j]});
                    colPQ[j].push({d, i + grid[i][j]});
                }
            }
        return d == INT_MAX ? -1 : d;                                        // d now belongs to (m-1, n-1)
    }
};
// ---- tests ----
int bfs(vector<vector<int>>& g) {
    int m = g.size(), n = g[0].size(); vector<vector<int>> dist(m, vector<int>(n, -1));
    queue<pair<int,int>> q; q.push({0,0}); dist[0][0] = 1;
    while (!q.empty()) {
        auto [i, j] = q.front(); q.pop();
        for (int k = j + 1; k <= min(n - 1, j + g[i][j]); k++) if (dist[i][k] < 0) { dist[i][k] = dist[i][j] + 1; q.push({i, k}); }
        for (int k = i + 1; k <= min(m - 1, i + g[i][j]); k++) if (dist[k][j] < 0) { dist[k][j] = dist[i][j] + 1; q.push({k, j}); }
    }
    return dist[m-1][n-1];
}
int main() {
    bool ok = true;
    vector<vector<int>> g1{{3,4,2,1},{4,2,3,1},{2,1,0,0},{2,4,0,0}}, g2{{3,4,2,1},{4,2,1,1},{2,1,1,0},{3,4,1,0}}, g3{{2,1,0},{1,0,0}};
    ok &= Solution().minimumVisitedCells(g1) == 4;
    ok &= Solution().minimumVisitedCells(g2) == 3;
    ok &= Solution().minimumVisitedCells(g3) == -1;
    mt19937 rng(13);
    for (int it = 0; it < 500 && ok; it++) {
        int m = 1 + rng() % 6, n = 1 + rng() % 6; vector<vector<int>> g(m, vector<int>(n));
        for (auto &r : g) for (auto &x : r) x = rng() % 4;
        g[m-1][n-1] = 0;
        if (Solution().minimumVisitedCells(g) != bfs(g)) ok = false;
    }
    cout << (ok ? "OK 2617" : "FAIL 2617") << "\n";
}
