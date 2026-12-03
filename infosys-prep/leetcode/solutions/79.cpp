// LC 79 Word Search
#include <bits/stdc++.h>
using namespace std;
class Solution {
    int m, n;
    bool dfs(vector<vector<char>>& b, const string& w, int k, int r, int c) {
        if (r < 0 || c < 0 || r >= m || c >= n || b[r][c] != w[k]) return false;
        if (k + 1 == (int)w.size()) return true;
        char saved = b[r][c];
        b[r][c] = '#';                                  // mark as used on the current path
        bool found = dfs(b, w, k + 1, r + 1, c) || dfs(b, w, k + 1, r - 1, c) ||
                     dfs(b, w, k + 1, r, c + 1) || dfs(b, w, k + 1, r, c - 1);
        b[r][c] = saved;                                // undo (backtrack)
        return found;
    }
public:
    bool exist(vector<vector<char>>& board, string word) {
        m = board.size(); n = board[0].size();
        // pruning: the board must contain enough of every letter
        unordered_map<char, int> have, need;
        for (auto &row : board) for (char ch : row) have[ch]++;
        for (char ch : word) if (++need[ch] > have[ch]) return false;
        // search from the rarer end of the word to cut branches early
        if (have[word.front()] > have[word.back()]) reverse(word.begin(), word.end());
        for (int r = 0; r < m; r++)
            for (int c = 0; c < n; c++)
                if (dfs(board, word, 0, r, c)) return true;
        return false;
    }
};
// ---- tests ----
bool brute(const vector<vector<char>>& b, const string& w) {   // DP over (cell, visited mask) states
    int m = b.size(), n = b[0].size(), C = m * n;
    set<pair<int, int>> cur;
    for (int i = 0; i < C; i++) if (b[i / n][i % n] == w[0]) cur.insert({i, 1 << i});
    for (size_t k = 1; k < w.size(); k++) {
        set<pair<int, int>> nx;
        for (auto [cell, mask] : cur) {
            int r = cell / n, c = cell % n; int dr[] = {1,-1,0,0}, dc[] = {0,0,1,-1};
            for (int d = 0; d < 4; d++) { int nr = r + dr[d], nc = c + dc[d]; if (nr < 0 || nc < 0 || nr >= m || nc >= n) continue;
                int id = nr * n + nc; if (mask >> id & 1) continue; if (b[nr][nc] != w[k]) continue; nx.insert({id, mask | 1 << id}); }
        }
        cur.swap(nx);
    }
    return !cur.empty();
}
int main() {
    bool ok = true;
    vector<vector<char>> B{{'A','B','C','E'},{'S','F','C','S'},{'A','D','E','E'}};
    auto chk = [&](vector<vector<char>> b, string w, bool exp) { bool r = Solution().exist(b, w); if (r != exp) { ok = false; cout << w << " got " << r << "\n"; } };
    chk(B, "ABCCED", true);
    chk(B, "SEE", true);
    chk(B, "ABCB", false);
    mt19937 rng(61);
    for (int it = 0; it < 400 && ok; it++) {
        int m = 1 + rng() % 3, n = 1 + rng() % 3; vector<vector<char>> b(m, vector<char>(n));
        for (auto &r : b) for (auto &x : r) x = 'a' + rng() % 2;
        int L = 1 + rng() % 6; string w; for (int i = 0; i < L; i++) w += char('a' + rng() % 2);
        chk(b, w, brute(b, w));
    }
    cout << (ok ? "OK 79" : "FAIL 79") << "\n";
}
