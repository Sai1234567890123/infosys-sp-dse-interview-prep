// LC 688 Knight Probability in Chessboard
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    double knightProbability(int n, int k, int row, int column) {
        int dr[8] = {1, 1, -1, -1, 2, 2, -2, -2}, dc[8] = {2, -2, 2, -2, 1, -1, 1, -1};
        vector<vector<double>> p(n, vector<double>(n, 0.0));  // p[r][c] = prob of being here after t moves
        p[row][column] = 1.0;
        for (int t = 0; t < k; t++) {
            vector<vector<double>> q(n, vector<double>(n, 0.0));
            for (int r = 0; r < n; r++)
                for (int c = 0; c < n; c++) {
                    if (p[r][c] == 0) continue;
                    for (int d = 0; d < 8; d++) {
                        int nr = r + dr[d], nc = c + dc[d];
                        if (nr >= 0 && nr < n && nc >= 0 && nc < n) q[nr][nc] += p[r][c] / 8.0;  // off-board mass is lost
                    }
                }
            p = q;
        }
        double total = 0;
        for (auto &rw : p) for (double v : rw) total += v;
        return total;
    }
};
// ---- tests ----
double brute(int n, int k, int r, int c) {
    if (r < 0 || r >= n || c < 0 || c >= n) return 0;
    if (k == 0) return 1;
    int dr[8] = {1, 1, -1, -1, 2, 2, -2, -2}, dc[8] = {2, -2, 2, -2, 1, -1, 1, -1}; double s = 0;
    for (int d = 0; d < 8; d++) s += brute(n, k - 1, r + dr[d], c + dc[d]) / 8;
    return s;
}
int main() {
    bool ok = true;
    ok &= fabs(Solution().knightProbability(3, 2, 0, 0) - 0.0625) < 1e-9;
    ok &= fabs(Solution().knightProbability(1, 0, 0, 0) - 1.0) < 1e-9;
    mt19937 rng(688);
    for (int it = 0; it < 200 && ok; it++) {
        int n = 1 + rng() % 5, k = rng() % 5, r = rng() % n, c = rng() % n;
        if (fabs(Solution().knightProbability(n, k, r, c) - brute(n, k, r, c)) > 1e-9) ok = false;
    }
    cout << (ok ? "OK 688" : "FAIL 688") << endl;
}
