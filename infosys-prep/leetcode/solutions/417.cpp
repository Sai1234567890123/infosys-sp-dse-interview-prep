// LC 417 Pacific Atlantic Water Flow
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<vector<int>> pacificAtlantic(vector<vector<int>>& heights) {
        int m = heights.size(), n = heights[0].size();
        vector<vector<char>> pac(m, vector<char>(n, 0)), atl(m, vector<char>(n, 0));
        // reverse flow: from the ocean, climb to neighbours that are >= current height
        auto bfs = [&](vector<vector<char>>& vis, vector<pair<int,int>> src) {
            queue<pair<int,int>> q;
            for (auto [r, c] : src) if (!vis[r][c]) { vis[r][c] = 1; q.push({r, c}); }
            int dr[] = {1,-1,0,0}, dc[] = {0,0,1,-1};
            while (!q.empty()) {
                auto [r, c] = q.front(); q.pop();
                for (int d = 0; d < 4; d++) {
                    int a = r + dr[d], b = c + dc[d];
                    if (a < 0 || b < 0 || a >= m || b >= n || vis[a][b] || heights[a][b] < heights[r][c]) continue;
                    vis[a][b] = 1; q.push({a, b});
                }
            }
        };
        vector<pair<int,int>> ps, as;
        for (int i = 0; i < m; i++) { ps.push_back({i, 0}); as.push_back({i, n - 1}); }
        for (int j = 0; j < n; j++) { ps.push_back({0, j}); as.push_back({m - 1, j}); }
        bfs(pac, ps); bfs(atl, as);
        vector<vector<int>> res;
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++)
                if (pac[i][j] && atl[i][j]) res.push_back({i, j});   // reachable from both oceans
        return res;
    }
};
// ---- tests ----
vector<vector<int>> brute(vector<vector<int>>& h) {   // forward DFS from every cell
    int m = h.size(), n = h[0].size(); vector<vector<int>> res;
    for (int i = 0; i < m; i++) for (int j = 0; j < n; j++) {
        vector<vector<bool>> v(m, vector<bool>(n)); vector<pair<int,int>> st{{i, j}}; v[i][j] = true; bool P = false, A = false;
        while (!st.empty()) { auto [r, c] = st.back(); st.pop_back();
            P = P || r == 0 || c == 0;
            A = A || r == m - 1 || c == n - 1;
            int dr[] = {1,-1,0,0}, dc[] = {0,0,1,-1};
            for (int d = 0; d < 4; d++) { int a = r + dr[d], b = c + dc[d];
                if (a >= 0 && b >= 0 && a < m && b < n && !v[a][b] && h[a][b] <= h[r][c]) { v[a][b] = true; st.push_back({a, b}); } } }
        if (P && A) res.push_back({i, j});
    }
    return res;
}
int main() {
    bool ok = true;
    auto chk = [&](vector<vector<int>> h, vector<vector<int>> exp) {
        Solution s; auto got = s.pacificAtlantic(h); sort(got.begin(), got.end()); sort(exp.begin(), exp.end()); return got == exp; };
    if (!chk({{1,2,2,3,5},{3,2,3,4,4},{2,4,5,3,1},{6,7,1,4,5},{5,1,1,2,4}}, {{0,4},{1,3},{1,4},{2,2},{3,0},{3,1},{4,0}})) { ok = false; cout << "FAIL 417 ex1\n"; }
    if (!chk({{1}}, {{0,0}})) { ok = false; cout << "FAIL 417 ex2\n"; }
    mt19937 rng(417);
    for (int it = 0; it < 400 && ok; it++) {
        int m = rng() % 6 + 1, n = rng() % 6 + 1; vector<vector<int>> h(m, vector<int>(n));
        for (auto& r : h) for (int& x : r) x = rng() % 5;
        if (!chk(h, brute(h))) { ok = false; cout << "FAIL 417 brute\n"; }
    }
    if (ok) cout << "OK 417\n";
}
