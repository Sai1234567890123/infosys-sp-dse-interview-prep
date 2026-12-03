// LC 2906 Construct Product Matrix
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<vector<int>> constructProductMatrix(vector<vector<int>>& grid) {
        const int MOD = 12345;                       // not prime, so no modular division
        int n = grid.size(), m = grid[0].size(), total = n * m;
        vector<vector<int>> p(n, vector<int>(m));
        // pass 1: p[k] = product of all cells before k (row-major order)
        long long pre = 1;
        for (int k = 0; k < total; k++) {
            p[k / m][k % m] = pre;
            pre = pre * (grid[k / m][k % m] % MOD) % MOD;
        }
        // pass 2: multiply by the product of all cells after k
        long long suf = 1;
        for (int k = total - 1; k >= 0; k--) {
            p[k / m][k % m] = p[k / m][k % m] * suf % MOD;
            suf = suf * (grid[k / m][k % m] % MOD) % MOD;
        }
        return p;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    vector<vector<int>> g1 = {{1,2},{3,4}}, g2 = {{12345},{2},{1}};
    if (Solution().constructProductMatrix(g1) != vector<vector<int>>{{24,12},{8,6}}) { ok = false; cout << "FAIL 2906 ex1\n"; }
    if (Solution().constructProductMatrix(g2) != vector<vector<int>>{{2},{0},{0}}) { ok = false; cout << "FAIL 2906 ex2\n"; }
    mt19937 rng(2906);
    for (int it = 0; it < 300 && ok; it++) {
        int n = rng() % 4 + 1, m = rng() % 4 + 1; if (n * m < 2) m = 2;
        vector<vector<int>> g(n, vector<int>(m)); for (auto& r : g) for (auto& x : r) x = rng() % 1000000000 + 1;
        auto p = Solution().constructProductMatrix(g);
        for (int i = 0; i < n; i++) for (int j = 0; j < m; j++) {
            long long e = 1; for (int a = 0; a < n; a++) for (int b = 0; b < m; b++) if (a != i || b != j) e = e * (g[a][b] % 12345) % 12345;
            if (p[i][j] != e) ok = false;
        }
        if (!ok) cout << "FAIL 2906 brute\n";
    }
    if (ok) cout << "OK 2906\n";
}
