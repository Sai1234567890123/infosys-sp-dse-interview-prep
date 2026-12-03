// LC 2018 Check if Word Can Be Placed In Crossword
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // Does a maximal run of non-'#' cells fit the word read forward or backward?
    bool fits(const string& seg, const string& w) {
        if (seg.size() != w.size()) return false;            // a word must fill the whole slot
        bool fwd = true, bwd = true;
        int k = w.size();
        for (int i = 0; i < k; i++) {
            if (seg[i] != ' ' && seg[i] != w[i]) fwd = false;
            if (seg[i] != ' ' && seg[i] != w[k-1-i]) bwd = false;
        }
        return fwd || bwd;
    }
    bool scan(const vector<string>& lines, const string& w) {
        for (auto &line : lines) {
            string seg;
            for (size_t i = 0; i <= line.size(); i++) {
                if (i == line.size() || line[i] == '#') { if (fits(seg, w)) return true; seg.clear(); }
                else seg += line[i];
            }
        }
        return false;
    }
public:
    bool placeWordInCrossword(vector<vector<char>>& board, string word) {
        int m = board.size(), n = board[0].size();
        vector<string> rows(m, string(n, ' ')), cols(n, string(m, ' '));
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++) rows[i][j] = cols[j][i] = board[i][j];
        return scan(rows, word) || scan(cols, word);          // reversed directions are checked inside fits
    }
};
// ---- tests ----
bool brute(vector<vector<char>>& b, const string& w) {
    int m = b.size(), n = b[0].size(), k = w.size(); int dr[4] = {0,0,1,-1}, dc[4] = {1,-1,0,0};
    auto blocked = [&](int r, int c) { return r < 0 || r >= m || c < 0 || c >= n || b[r][c] == '#'; };
    for (int r = 0; r < m; r++) for (int c = 0; c < n; c++) for (int d = 0; d < 4; d++) {
        if (!blocked(r - dr[d], c - dc[d])) continue;
        bool good = true;
        for (int t = 0; t < k && good; t++) { int rr = r + dr[d] * t, cc = c + dc[d] * t; if (blocked(rr, cc) || (b[rr][cc] != ' ' && b[rr][cc] != w[t])) good = false; }
        if (good && blocked(r + dr[d] * k, c + dc[d] * k)) return true;
    }
    return false;
}
vector<vector<char>> mk(vector<string> v) { vector<vector<char>> b; for (auto &s : v) b.push_back(vector<char>(s.begin(), s.end())); return b; }
int main() {
    bool ok = true;
    auto b1 = mk({"# #", "  #", "#c "}), b2 = mk({" #a", " #c", " #a"}), b3 = mk({"# #", "  #", "# c"});
    ok &= Solution().placeWordInCrossword(b1, "abc") == true;
    ok &= Solution().placeWordInCrossword(b2, "ac") == false;
    ok &= Solution().placeWordInCrossword(b3, "ca") == true;
    mt19937 rng(19); const string al = "  #ab";
    for (int it = 0; it < 500 && ok; it++) {
        int m = 1 + rng() % 4, n = 1 + rng() % 4; vector<vector<char>> b(m, vector<char>(n));
        for (auto &r : b) for (auto &x : r) x = al[rng() % 5];
        int k = 1 + rng() % max(m, n); string w; for (int i = 0; i < k; i++) w += char('a' + rng() % 2);
        if (Solution().placeWordInCrossword(b, w) != brute(b, w)) ok = false;
    }
    cout << (ok ? "OK 2018" : "FAIL 2018") << "\n";
}
