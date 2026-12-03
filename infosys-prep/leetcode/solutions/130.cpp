// LC 130 Surrounded Regions
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    void solve(vector<vector<char>>& board) {
        int m = board.size(), n = board[0].size();
        queue<pair<int,int>> q;
        // every 'O' connected to the border survives: mark it 'S' (safe) by BFS from the border
        for (int i = 0; i < m; i++) for (int j = 0; j < n; j++)
            if ((i == 0 || j == 0 || i == m - 1 || j == n - 1) && board[i][j] == 'O') { board[i][j] = 'S'; q.push({i, j}); }
        int dr[4] = {1, -1, 0, 0}, dc[4] = {0, 0, 1, -1};
        while (!q.empty()) {
            auto [r, c] = q.front(); q.pop();
            for (int d = 0; d < 4; d++) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr >= 0 && nc >= 0 && nr < m && nc < n && board[nr][nc] == 'O') { board[nr][nc] = 'S'; q.push({nr, nc}); }
            }
        }
        for (auto& row : board) for (char& ch : row)
            ch = (ch == 'S') ? 'O' : 'X';              // unmarked 'O's are surrounded -> captured
    }
};
// ---- tests ----
vector<vector<char>> brute(vector<vector<char>> b) {
    int m = b.size(), n = b[0].size(); auto res = b;
    for (int i = 0; i < m; i++) for (int j = 0; j < n; j++) if (b[i][j] == 'O') {
        vector<vector<int>> vis(m, vector<int>(n, 0)); bool edge = false; vector<pair<int,int>> st{{i, j}}; vis[i][j] = 1;
        while (!st.empty()) {
            auto [r, c] = st.back(); st.pop_back();
            if (r == 0 || c == 0 || r == m - 1 || c == n - 1) edge = true;
            int dr[4] = {1,-1,0,0}, dc[4] = {0,0,1,-1};
            for (int d = 0; d < 4; d++) { int nr = r + dr[d], nc = c + dc[d];
                if (nr >= 0 && nc >= 0 && nr < m && nc < n && b[nr][nc] == 'O' && !vis[nr][nc]) { vis[nr][nc] = 1; st.push_back({nr, nc}); } }
        }
        if (!edge) res[i][j] = 'X';
    }
    return res;
}
int main() {
    bool ok = true;
    { vector<vector<char>> b{{'X','X','X','X'},{'X','O','O','X'},{'X','X','O','X'},{'X','O','X','X'}};
      Solution().solve(b);
      ok &= b == vector<vector<char>>({{'X','X','X','X'},{'X','X','X','X'},{'X','X','X','X'},{'X','O','X','X'}}); }
    { vector<vector<char>> b{{'X'}}; Solution().solve(b); ok &= b == vector<vector<char>>({{'X'}}); }
    mt19937 rng(71);
    for (int it = 0; it < 300 && ok; it++) {
        int m = 1 + rng() % 6, n = 1 + rng() % 6; vector<vector<char>> b(m, vector<char>(n));
        for (auto& r : b) for (auto& v : r) v = rng() % 2 ? 'O' : 'X';
        auto e = brute(b); Solution().solve(b);
        if (b != e) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 130" : "FAIL 130") << "\n";
}
