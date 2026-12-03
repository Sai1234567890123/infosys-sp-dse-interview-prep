// LC 782 Transform to Chessboard
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int movesToChessboard(vector<vector<int>>& board) {
        int n = board.size();
        // Swaps keep each row equal to row 0 or to its complement (same for columns),
        // so every 2x2 "rectangle" corner XOR must be 0.
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                if (board[0][0] ^ board[i][0] ^ board[0][j] ^ board[i][j]) return -1;
        int rowOnes = 0, colOnes = 0, rowMis = 0, colMis = 0;
        for (int i = 0; i < n; i++) {
            rowOnes += board[0][i];
            colOnes += board[i][0];
            rowMis += board[i][0] == i % 2;          // mismatches vs pattern 1,0,1,0... down column 0
            colMis += board[0][i] == i % 2;          // same along row 0
        }
        // ones and zeros must be balanced in the first row and column
        if (rowOnes < n / 2 || rowOnes > (n + 1) / 2) return -1;
        if (colOnes < n / 2 || colOnes > (n + 1) / 2) return -1;
        if (n % 2) {                                  // odd n: only one target pattern has the right parity
            if (rowMis % 2) rowMis = n - rowMis;
            if (colMis % 2) colMis = n - colMis;
        } else {                                      // even n: pick the cheaper of the two patterns
            rowMis = min(rowMis, n - rowMis);
            colMis = min(colMis, n - colMis);
        }
        return (rowMis + colMis) / 2;                 // each swap fixes two misplaced lines
    }
};
// ---- tests ----
int brute(vector<vector<int>> b) {
    int n = b.size();
    auto enc = [&](const vector<vector<int>>& g) { int c = 0; for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) c = c * 2 + g[i][j]; return c; };
    auto dec = [&](int c) { vector<vector<int>> g(n, vector<int>(n)); for (int i = n - 1; i >= 0; i--) for (int j = n - 1; j >= 0; j--) { g[i][j] = c & 1; c >>= 1; } return g; };
    auto isChess = [&](const vector<vector<int>>& g) { for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) { if (i + 1 < n && g[i][j] == g[i + 1][j]) return false; if (j + 1 < n && g[i][j] == g[i][j + 1]) return false; } return true; };
    map<int, int> dist; queue<int> q;
    int s = enc(b); dist[s] = 0; q.push(s);
    while (!q.empty()) {
        int c = q.front(); q.pop();
        auto g = dec(c);
        if (isChess(g)) return dist[c];
        for (int a = 0; a < n; a++) for (int bb = a + 1; bb < n; bb++) {
            auto h = g; swap(h[a], h[bb]);
            int e = enc(h); if (!dist.count(e)) { dist[e] = dist[c] + 1; q.push(e); }
            h = g; for (int i = 0; i < n; i++) swap(h[i][a], h[i][bb]);
            e = enc(h); if (!dist.count(e)) { dist[e] = dist[c] + 1; q.push(e); }
        }
    }
    return -1;
}
int main() {
    bool good = true;
    auto check = [&](vector<vector<int>> b, int exp) {
        int got = Solution().movesToChessboard(b);
        if (got != exp) { good = false; printf("FAIL 782 got %d exp %d\n", got, exp); }
    };
    check({{0,1,1,0},{0,1,1,0},{1,0,0,1},{1,0,0,1}}, 2);
    check({{0,1},{1,0}}, 0);
    check({{1,0},{1,0}}, -1);
    mt19937 rng(48);
    for (int t = 0; t < 300 && good; t++) {
        int n = 2 + rng() % 4;
        vector<vector<int>> b(n, vector<int>(n));
        int st = rng() % 2;
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) b[i][j] = (i + j + st) % 2;
        vector<int> pr(n), pc(n); iota(pr.begin(), pr.end(), 0); iota(pc.begin(), pc.end(), 0);
        shuffle(pr.begin(), pr.end(), rng); shuffle(pc.begin(), pc.end(), rng);
        vector<vector<int>> c(n, vector<int>(n));
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) c[i][j] = b[pr[i]][pc[j]];
        if (rng() % 3 == 0) c[rng() % n][rng() % n] ^= 1;   // sometimes make it impossible
        if (rng() % 6 == 0) for (auto& r : c) for (auto& x : r) x = rng() % 2;
        check(c, brute(c));
    }
    if (good) puts("OK 782");
}
