// LC 1301 Number of Paths with Max Score
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> pathsWithMaxScore(vector<string>& board) {
        const int MOD = 1e9 + 7;
        int n = board.size();
        // best[i][j] = max score from S to (i, j), ways[i][j] = number of paths reaching that max
        vector<vector<int>> best(n + 1, vector<int>(n + 1, -1)), ways(n + 1, vector<int>(n + 1, 0));
        best[n - 1][n - 1] = 0; ways[n - 1][n - 1] = 1;
        for (int i = n - 1; i >= 0; i--)
            for (int j = n - 1; j >= 0; j--) {
                if (board[i][j] == 'X' || (i == n - 1 && j == n - 1)) continue;
                // we come from below, right, or below-right (moves go up / left / up-left)
                int from[3][2] = {{i + 1, j}, {i, j + 1}, {i + 1, j + 1}};
                int b = -1; long long w = 0;
                for (auto& f : from) {
                    int pb = best[f[0]][f[1]];
                    if (pb < 0) continue;                        // unreachable or out of board
                    if (pb > b) { b = pb; w = ways[f[0]][f[1]]; }
                    else if (pb == b) w += ways[f[0]][f[1]];
                }
                if (b < 0) continue;
                int val = isdigit(board[i][j]) ? board[i][j] - '0' : 0;   // 'E' adds nothing
                best[i][j] = b + val;
                ways[i][j] = w % MOD;
            }
        if (best[0][0] < 0) return {0, 0};
        return {best[0][0], ways[0][0]};
    }
};
// ---- tests ----
void dfs(vector<string>& b, int i, int j, int s, int& bs, long long& cnt) {
    if (i < 0 || j < 0 || b[i][j] == 'X') return;
    if (i == 0 && j == 0) { if (s > bs) { bs = s; cnt = 1; } else if (s == bs) cnt++; return; }
    int v = isdigit(b[i][j]) ? b[i][j] - '0' : 0;
    dfs(b, i - 1, j, s + v, bs, cnt); dfs(b, i, j - 1, s + v, bs, cnt); dfs(b, i - 1, j - 1, s + v, bs, cnt);
}
int main() {
    bool ok = true;
    vector<vector<string>> in = {{"E23","2X2","12S"},{"E12","1X1","21S"},{"E11","XXX","11S"}}; vector<vector<int>> out = {{7,1},{4,2},{0,0}};
    for (int i = 0; i < 3; i++) if (Solution().pathsWithMaxScore(in[i]) != out[i]) { ok = false; cout << "FAIL 1301 ex" << i + 1 << "\n"; }
    mt19937 rng(1301);
    for (int it = 0; it < 300 && ok; it++) {
        int n = rng() % 4 + 2; vector<string> b(n, string(n, '1'));
        for (auto& r : b) for (auto& c : r) c = rng() % 4 == 0 ? 'X' : char('1' + rng() % 3);
        b[0][0] = 'E'; b[n - 1][n - 1] = 'S';
        int bs = -1; long long cnt = 0; dfs(b, n - 1, n - 1, 0, bs, cnt);
        vector<int> e = bs < 0 ? vector<int>{0, 0} : vector<int>{bs, (int)cnt};
        if (Solution().pathsWithMaxScore(b) != e) { ok = false; cout << "FAIL 1301 brute\n"; }
    }
    if (ok) cout << "OK 1301\n";
}
