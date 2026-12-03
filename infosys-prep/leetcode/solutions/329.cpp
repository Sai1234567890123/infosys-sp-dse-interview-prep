// LC 329 Longest Increasing Path in a Matrix
#include <bits/stdc++.h>
using namespace std;
class Solution {
    int R, C;
    vector<vector<int>> memo;
    int dfs(vector<vector<int>>& g, int r, int c) {
        if (memo[r][c]) return memo[r][c];          // already computed (paths are acyclic: values strictly rise)
        static const int dr[] = {1,-1,0,0}, dc[] = {0,0,1,-1};
        int best = 1;
        for (int d = 0; d < 4; d++) {
            int nr = r + dr[d], nc = c + dc[d];
            if (nr >= 0 && nr < R && nc >= 0 && nc < C && g[nr][nc] > g[r][c])
                best = max(best, 1 + dfs(g, nr, nc));
        }
        return memo[r][c] = best;
    }
public:
    int longestIncreasingPath(vector<vector<int>>& matrix) {
        R = matrix.size(); C = matrix[0].size();
        memo.assign(R, vector<int>(C, 0));
        int ans = 0;
        for (int r = 0; r < R; r++) for (int c = 0; c < C; c++) ans = max(ans, dfs(matrix, r, c));
        return ans;
    }
};
// ---- tests ----
int bruteFrom(vector<vector<int>>& g, int r, int c) { // plain DFS, no memo
    int best = 1, dr[] = {1,-1,0,0}, dc[] = {0,0,1,-1};
    for (int d = 0; d < 4; d++) { int nr = r + dr[d], nc = c + dc[d];
        if (nr >= 0 && nr < (int)g.size() && nc >= 0 && nc < (int)g[0].size() && g[nr][nc] > g[r][c]) best = max(best, 1 + bruteFrom(g, nr, nc)); }
    return best;
}
int main() {
    bool ok = true;
    vector<vector<vector<int>>> in = {{{9,9,4},{6,6,8},{2,1,1}},{{3,4,5},{3,2,6},{2,2,1}},{{1}}}; vector<int> out = {4,4,1};
    for (int i = 0; i < 3; i++) if (Solution().longestIncreasingPath(in[i]) != out[i]) { ok = false; cout << "FAIL 329 ex" << i + 1 << "\n"; }
    mt19937 rng(4);
    for (int it = 0; it < 400 && ok; it++) {
        int R = rng() % 4 + 1, C = rng() % 4 + 1; vector<vector<int>> g(R, vector<int>(C));
        for (auto& row : g) for (auto& x : row) x = rng() % 10;
        int b = 0; for (int r = 0; r < R; r++) for (int c = 0; c < C; c++) b = max(b, bruteFrom(g, r, c));
        if (Solution().longestIncreasingPath(g) != b) { ok = false; cout << "FAIL 329 brute\n"; }
    }
    if (ok) cout << "OK 329\n";
}
