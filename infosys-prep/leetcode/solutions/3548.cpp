// LC 3548 Equal Sum Grid Partition II
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // try every horizontal cut of g (vertical cuts are handled by transposing)
    bool horizontal(const vector<vector<int>>& g) {
        int m = g.size(), n = g[0].size();
        const int MAXV = 100000;
        vector<int> cntTop(MAXV + 1, 0), cntBot(MAXV + 1, 0);
        long long top = 0, bot = 0;
        for (auto& row : g) for (int x : row) { bot += x; cntBot[x]++; }
        // can a section of rows r1..r2 (all n columns) drop one cell of value d and stay connected?
        auto canDrop = [&](int r1, int r2, long long d, const vector<int>& cnt) {
            if (d > MAXV) return false;
            int h = r2 - r1 + 1;
            if (n == 1) return g[r1][0] == d || g[r2][0] == d;            // a column: only its two ends
            if (h == 1) return g[r1][0] == d || g[r1][n - 1] == d;        // a row: only its two ends
            return cnt[d] > 0;                                            // 2+ rows and cols: any cell
        };
        for (int i = 0; i + 1 < m; i++) {                // cut below row i
            for (int x : g[i]) { top += x; bot -= x; cntTop[x]++; cntBot[x]--; }
            if (top == bot) return true;
            if (top > bot && canDrop(0, i, top - bot, cntTop)) return true;
            if (bot > top && canDrop(i + 1, m - 1, bot - top, cntBot)) return true;
        }
        return false;
    }
public:
    bool canPartitionGrid(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size();
        if (horizontal(grid)) return true;
        vector<vector<int>> t(n, vector<int>(m));        // transpose: vertical cuts become horizontal
        for (int i = 0; i < m; i++) for (int j = 0; j < n; j++) t[j][i] = grid[i][j];
        return horizontal(t);
    }
};
// ---- tests ----
bool connectedWithout(const vector<pair<int,int>>& cells, int skip) {
    set<pair<int,int>> s; for (int i = 0; i < (int)cells.size(); i++) if (i != skip) s.insert(cells[i]);
    if (s.empty()) return false;
    set<pair<int,int>> vis; queue<pair<int,int>> q; q.push(*s.begin()); vis.insert(*s.begin());
    while (!q.empty()) { auto [r, c] = q.front(); q.pop(); for (auto [dr, dc] : vector<pair<int,int>>{{1,0},{-1,0},{0,1},{0,-1}}) { pair<int,int> nb{r + dr, c + dc}; if (s.count(nb) && !vis.count(nb)) { vis.insert(nb); q.push(nb); } } }
    return vis.size() == s.size();
}
bool tryParts(const vector<vector<int>>& g, vector<pair<int,int>> A, vector<pair<int,int>> B) {
    long long sa = 0, sb = 0; for (auto [r, c] : A) sa += g[r][c]; for (auto [r, c] : B) sb += g[r][c];
    if (sa == sb) return true;
    for (int i = 0; i < (int)A.size(); i++) if (sa - g[A[i].first][A[i].second] == sb && connectedWithout(A, i)) return true;
    for (int i = 0; i < (int)B.size(); i++) if (sb - g[B[i].first][B[i].second] == sa && connectedWithout(B, i)) return true;
    return false;
}
bool brute(vector<vector<int>> g) {
    int m = g.size(), n = g[0].size();
    for (int cut = 1; cut < m; cut++) { vector<pair<int,int>> A, B; for (int i = 0; i < m; i++) for (int j = 0; j < n; j++) (i < cut ? A : B).push_back({i, j}); if (tryParts(g, A, B)) return true; }
    for (int cut = 1; cut < n; cut++) { vector<pair<int,int>> A, B; for (int i = 0; i < m; i++) for (int j = 0; j < n; j++) (j < cut ? A : B).push_back({i, j}); if (tryParts(g, A, B)) return true; }
    return false;
}
int main() {
    bool ok = true;
    { vector<vector<int>> g{{1,4},{2,3}}; ok &= Solution().canPartitionGrid(g) == true; }
    { vector<vector<int>> g{{1,2},{3,4}}; ok &= Solution().canPartitionGrid(g) == true; }
    { vector<vector<int>> g{{1,2,4},{2,3,5}}; ok &= Solution().canPartitionGrid(g) == false; }
    { vector<vector<int>> g{{4,1,8},{3,2,6}}; ok &= Solution().canPartitionGrid(g) == false; }
    mt19937 rng(28);
    for (int it = 0; it < 600 && ok; it++) {
        int m = 1 + rng() % 4, n = 1 + rng() % 4; if (m * n < 2) continue;
        vector<vector<int>> g(m, vector<int>(n)); for (auto& r : g) for (auto& x : r) x = 1 + rng() % 5;
        if (Solution().canPartitionGrid(g) != brute(g)) { ok = false; for (auto& r : g) { for (int x : r) cout << x << " "; cout << "\n"; } }
    }
    cout << (ok ? "OK 3548" : "FAIL 3548") << "\n";
}
