// LC 2267 Check if There Is a Valid Parentheses String Path
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool hasValidPath(vector<vector<char>>& grid) {
        int m = grid.size(), n = grid[0].size();
        if ((m + n - 1) % 2 == 1) return false;              // odd length can never balance
        if (grid[0][0] == ')' || grid[m-1][n-1] == '(') return false;
        // can[i][j] bit b = some path from (0,0) to (i,j) has open-count minus close-count == b (never negative)
        vector<vector<bitset<208>>> can(m, vector<bitset<208>>(n));
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++) {
                bitset<208> in;
                if (i == 0 && j == 0) in[0] = 1;                // empty prefix has balance 0
                if (i > 0) in |= can[i-1][j];
                if (j > 0) in |= can[i][j-1];
                // '(' raises every balance by 1; ')' lowers it, and balance 0 falls off (would go negative)
                can[i][j] = (grid[i][j] == '(') ? (in << 1) : (in >> 1);
            }
        return can[m-1][n-1][0];
    }
};
// ---- tests ----
bool brute(vector<vector<char>>& g, int i, int j, int bal) {
    int m = g.size(), n = g[0].size();
    bal += g[i][j] == '(' ? 1 : -1;
    if (bal < 0) return false;
    if (i == m - 1 && j == n - 1) return bal == 0;
    return (i + 1 < m && brute(g, i + 1, j, bal)) || (j + 1 < n && brute(g, i, j + 1, bal));
}
int main() {
    bool ok = true;
    vector<vector<char>> g1{{'(','(','('},{')','(',')'},{'(','(',')'},{'(','(',')'}};
    vector<vector<char>> g2{{')',')'},{'(','('}};
    ok &= Solution().hasValidPath(g1) == true;
    ok &= Solution().hasValidPath(g2) == false;
    mt19937 rng(7);
    for (int it = 0; it < 500 && ok; it++) {
        int m = 1 + rng() % 5, n = 1 + rng() % 5;
        vector<vector<char>> g(m, vector<char>(n));
        for (auto &r : g) for (auto &c : r) c = (rng() % 100 < 55) ? '(' : ')';
        if (Solution().hasValidPath(g) != brute(g, 0, 0, 0)) { ok = false; cout << "mismatch m=" << m << " n=" << n << "\n"; }
    }
    cout << (ok ? "OK 2267" : "FAIL 2267") << "\n";
}
