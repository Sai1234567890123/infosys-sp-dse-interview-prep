// LC 2732 Find a Good Subset of the Matrix
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> goodSubsetofBinaryMatrix(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size();
        // Fact: if any good subset exists, there is one with 1 row (all zeros) or 2 rows (no common 1).
        // With n <= 5 there are only 32 row patterns, so keep the first row of each pattern.
        vector<int> firstRow(1 << n, -1);
        for (int i = 0; i < m; i++) {
            int mask = 0;
            for (int j = 0; j < n; j++) mask |= grid[i][j] << j;
            if (mask == 0) return {i};                // a zero row is good by itself
            if (firstRow[mask] == -1) firstRow[mask] = i;
        }
        for (int a = 1; a < (1 << n); a++)
            for (int b = a + 1; b < (1 << n); b++)
                if (firstRow[a] != -1 && firstRow[b] != -1 && (a & b) == 0) {
                    int x = firstRow[a], y = firstRow[b];
                    return {min(x, y), max(x, y)};
                }
        return {};
    }
};
// ---- tests ----
bool isGood(vector<vector<int>>& g, vector<int>& rows) {
    if (rows.empty() || !is_sorted(rows.begin(), rows.end())) return false;
    for (size_t i = 1; i < rows.size(); i++) if (rows[i] == rows[i - 1]) return false;
    int k = rows.size();
    for (size_t j = 0; j < g[0].size(); j++) { int s = 0; for (int r : rows) s += g[r][j]; if (s > k / 2) return false; }
    return true;
}
bool anyGood(vector<vector<int>>& g) {
    int m = g.size();
    for (int s = 1; s < (1 << m); s++) { vector<int> r; for (int i = 0; i < m; i++) if (s >> i & 1) r.push_back(i); if (isGood(g, r)) return true; }
    return false;
}
int main() {
    bool good = true;
    auto check = [&](vector<vector<int>> g, bool exists) {
        auto got = Solution().goodSubsetofBinaryMatrix(g);
        bool ok = exists ? isGood(g, got) : got.empty();
        if (!ok) { good = false; printf("FAIL 2732 size %d exists %d\n", (int)got.size(), exists); }
    };
    check({{0,1,1,0},{0,0,0,1},{1,1,1,1}}, true);
    check({{0}}, true);
    check({{1,1,1},{1,1,1}}, false);
    mt19937 rng(48);
    for (int t = 0; t < 400 && good; t++) {
        int m = 1 + rng() % 9, n = 1 + rng() % 5;
        vector<vector<int>> g(m, vector<int>(n));
        for (auto& r : g) for (auto& x : r) x = rng() % 3 != 0;
        check(g, anyGood(g));
    }
    if (good) puts("OK 2732");
}
