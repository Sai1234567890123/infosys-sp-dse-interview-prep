// LC 1992 Find All Groups of Farmland
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<vector<int>> findFarmland(vector<vector<int>>& land) {
        int m = land.size(), n = land[0].size();
        vector<vector<int>> res;
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++) {
                // a top-left corner has no farmland above it and none to its left
                if (land[i][j] != 1 || (i > 0 && land[i-1][j]) || (j > 0 && land[i][j-1])) continue;
                int r = i, c = j;
                while (r + 1 < m && land[r+1][j]) r++;   // groups are rectangles, so walk
                while (c + 1 < n && land[i][c+1]) c++;   // down and right to find the far corner
                res.push_back({i, j, r, c});
            }
        return res;
    }
};
// ---- tests ----
vector<vector<int>> brute(vector<vector<int>> g) {   // flood fill, take bounding box
    int m = g.size(), n = g[0].size(); vector<vector<int>> res;
    for (int i = 0; i < m; i++) for (int j = 0; j < n; j++) if (g[i][j] == 1) {
        int r1 = i, c1 = j, r2 = i, c2 = j; vector<pair<int,int>> st{{i, j}}; g[i][j] = 0;
        while (!st.empty()) { auto [r, c] = st.back(); st.pop_back();
            r1 = min(r1, r); c1 = min(c1, c); r2 = max(r2, r); c2 = max(c2, c);
            int dr[] = {1,-1,0,0}, dc[] = {0,0,1,-1};
            for (int d = 0; d < 4; d++) { int a = r + dr[d], b = c + dc[d];
                if (a >= 0 && b >= 0 && a < m && b < n && g[a][b] == 1) { g[a][b] = 0; st.push_back({a, b}); } } }
        res.push_back({r1, c1, r2, c2});
    }
    return res;
}
int main() {
    bool ok = true;
    auto chk = [&](vector<vector<int>> land, vector<vector<int>> exp) {
        Solution s; auto got = s.findFarmland(land); sort(got.begin(), got.end()); sort(exp.begin(), exp.end());
        return got == exp;
    };
    if (!chk({{1,0,0},{0,1,1},{0,1,1}}, {{0,0,0,0},{1,1,2,2}})) { ok = false; cout << "FAIL 1992 ex1\n"; }
    if (!chk({{1,1},{1,1}}, {{0,0,1,1}})) { ok = false; cout << "FAIL 1992 ex2\n"; }
    if (!chk({{0}}, {})) { ok = false; cout << "FAIL 1992 ex3\n"; }
    mt19937 rng(1992);
    for (int it = 0; it < 500 && ok; it++) {
        int m = rng() % 7 + 1, n = rng() % 7 + 1; vector<vector<int>> g(m, vector<int>(n, 0));
        for (int k = 0; k < 6; k++) {   // try to drop non-touching rectangles
            int r1 = rng() % m, c1 = rng() % n, r2 = r1 + rng() % (m - r1), c2 = c1 + rng() % (n - c1);
            bool fine = true;
            for (int r = r1 - 1; r <= r2 + 1; r++) for (int c = c1 - 1; c <= c2 + 1; c++) {
                bool corner = (r == r1 - 1 || r == r2 + 1) && (c == c1 - 1 || c == c2 + 1);
                if (!corner && r >= 0 && c >= 0 && r < m && c < n && g[r][c]) fine = false; }
            if (fine) for (int r = r1; r <= r2; r++) for (int c = c1; c <= c2; c++) g[r][c] = 1;
        }
        if (!chk(g, brute(g))) { ok = false; cout << "FAIL 1992 brute\n"; }
    }
    if (ok) cout << "OK 1992\n";
}
