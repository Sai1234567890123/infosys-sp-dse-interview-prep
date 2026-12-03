// LC 1444 Number of Ways of Cutting a Pizza
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int ways(vector<string>& pizza, int k) {
        const int MOD = 1e9 + 7;
        int R = pizza.size(), C = pizza[0].size();
        // apples[i][j] = number of apples in the sub-pizza with top-left (i, j)
        vector<vector<int>> apples(R + 1, vector<int>(C + 1, 0));
        for (int i = R - 1; i >= 0; i--)
            for (int j = C - 1; j >= 0; j--)
                apples[i][j] = (pizza[i][j] == 'A') + apples[i + 1][j] + apples[i][j + 1] - apples[i + 1][j + 1];
        // dp[p][i][j] = ways to cut sub-pizza (i, j) into p pieces, each with an apple
        vector<vector<vector<long long>>> dp(k + 1, vector<vector<long long>>(R + 1, vector<long long>(C + 1, 0)));
        for (int i = 0; i < R; i++)
            for (int j = 0; j < C; j++) dp[1][i][j] = apples[i][j] > 0;
        for (int p = 2; p <= k; p++)
            for (int i = 0; i < R; i++)
                for (int j = 0; j < C; j++) {
                    long long w = 0;
                    for (int x = i + 1; x < R; x++)      // horizontal cut: upper rows i..x-1 given away
                        if (apples[i][j] - apples[x][j] > 0) w += dp[p - 1][x][j];
                    for (int y = j + 1; y < C; y++)      // vertical cut: left cols j..y-1 given away
                        if (apples[i][j] - apples[i][y] > 0) w += dp[p - 1][i][y];
                    dp[p][i][j] = w % MOD;
                }
        return dp[k][0][0];
    }
};
// ---- tests ----
int cntA(const vector<string>& g, int r1, int r2, int c1, int c2) { int s = 0; for (int i = r1; i < r2; i++) for (int j = c1; j < c2; j++) s += g[i][j] == 'A'; return s; }
long long brute(const vector<string>& g, int r, int c, int k) {   // plain recursion on the remaining piece
    int R = g.size(), C = g[0].size();
    if (k == 1) return cntA(g, r, R, c, C) > 0;
    long long w = 0;
    for (int x = r + 1; x < R; x++) if (cntA(g, r, x, c, C) > 0) w += brute(g, x, c, k - 1);
    for (int y = c + 1; y < C; y++) if (cntA(g, r, R, c, y) > 0) w += brute(g, r, y, k - 1);
    return w;
}
int main() {
    bool ok = true;
    vector<vector<string>> in = {{"A..","AAA","..."},{"A..","AA.","..."},{"A..","A..","..."}}; vector<int> ks = {3,3,1}, out = {3,1,1};
    for (int i = 0; i < 3; i++) if (Solution().ways(in[i], ks[i]) != out[i]) { ok = false; cout << "FAIL 1444 ex" << i + 1 << "\n"; }
    mt19937 rng(1444);
    for (int it = 0; it < 300 && ok; it++) {
        int R = rng() % 5 + 1, C = rng() % 5 + 1, k = rng() % 5 + 1; vector<string> g(R, string(C, '.'));
        for (auto& row : g) for (auto& ch : row) if (rng() % 2) ch = 'A';
        if (Solution().ways(g, k) != brute(g, 0, 0, k)) { ok = false; cout << "FAIL 1444 brute\n"; }
    }
    if (ok) cout << "OK 1444\n";
}
