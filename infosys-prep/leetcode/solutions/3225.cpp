// LC 3225 Maximum Score From Grid Operations
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long maximumScore(vector<vector<int>>& grid) {
        int n = grid.size();
        const long long NEG = LLONG_MIN / 4;
        // h[j] in [0, n] = number of black cells at the top of column j.
        // Column j earns the white cells in rows [h[j], max(h[j-1], h[j+1])), i.e. pre[max] - pre[h[j]].
        // D[a][b] = best score of columns 0..j-1 when h[j-1] = a and h[j] = b (h[-1] = 0 is a virtual column).
        vector<vector<long long>> D(n + 1, vector<long long>(n + 1, NEG));
        for (int b = 0; b <= n; b++) D[0][b] = 0;
        vector<long long> pre(n + 1), P(n + 1), S(n + 2);
        for (int j = 0; j < n; j++) {
            for (int i = 0; i < n; i++) pre[i+1] = pre[i] + grid[i][j];    // prefix sums of column j
            vector<vector<long long>> ND(n + 1, vector<long long>(n + 1, NEG));
            int maxC = (j == n - 1) ? 0 : n;                                // h[n] = 0 is a virtual column
            for (int b = 0; b <= n; b++) {
                // P[c] = max over a <= c of D[a][b]          (then the right neighbour c decides the reach)
                // S[c] = max over a >  c of D[a][b] + gain(a) (the left neighbour a decides the reach)
                for (int a = 0; a <= n; a++) P[a] = max(a ? P[a-1] : NEG, D[a][b]);
                S[n + 1] = NEG; S[n] = NEG;
                for (int a = n; a >= 1; a--) {
                    long long v = D[a][b] == NEG ? NEG : D[a][b] + (a > b ? pre[a] - pre[b] : 0);
                    S[a - 1] = max(S[a], v);
                }
                for (int c = 0; c <= maxC; c++) {
                    long long best = S[c];
                    if (P[c] != NEG) best = max(best, P[c] + (c > b ? pre[c] - pre[b] : 0));
                    ND[b][c] = best;
                }
            }
            D = ND;
        }
        long long ans = 0;
        for (int b = 0; b <= n; b++) ans = max(ans, D[b][0]);
        return ans;
    }
};
// ---- tests ----
long long brute(vector<vector<int>>& g) {
    int n = g.size(); long long best = 0; vector<int> h(n, 0);
    while (true) {
        long long sc = 0;
        for (int j = 0; j < n; j++) for (int i = 0; i < n; i++) {
            if (i < h[j]) continue;                        // black
            bool adj = (j > 0 && i < h[j-1]) || (j + 1 < n && i < h[j+1]);
            if (adj) sc += g[i][j];
        }
        best = max(best, sc);
        int p = 0; while (p < n && h[p] == n) h[p++] = 0;
        if (p == n) break;
        h[p]++;
    }
    return best;
}
int main() {
    bool ok = true;
    vector<vector<int>> g1{{0,0,0,0,0},{0,0,3,0,0},{0,1,0,0,0},{5,0,0,3,0},{0,0,0,0,2}};
    vector<vector<int>> g2{{10,9,0,0,15},{7,1,0,8,0},{5,20,0,11,0},{0,0,0,1,2},{8,12,1,10,3}};
    ok &= Solution().maximumScore(g1) == 11;
    ok &= Solution().maximumScore(g2) == 94;
    mt19937 rng(18);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 1 + rng() % 4; vector<vector<int>> g(n, vector<int>(n)); for (auto &r : g) for (auto &x : r) x = rng() % 10;
        if (Solution().maximumScore(g) != brute(g)) ok = false;
    }
    cout << (ok ? "OK 3225" : "FAIL 3225") << "\n";
}
