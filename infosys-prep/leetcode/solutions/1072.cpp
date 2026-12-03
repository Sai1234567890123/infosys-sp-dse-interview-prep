// LC 1072 Flip Columns For Maximum Number of Equal Rows
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxEqualRowsAfterFlips(vector<vector<int>>& matrix) {
        unordered_map<string, int> cnt;
        int best = 0;
        for (auto& row : matrix) {
            // two rows can become uniform together iff they are equal or exact complements,
            // so describe each row relative to its first cell
            string key(row.size(), '0');
            for (size_t j = 0; j < row.size(); j++) key[j] = '0' + (row[j] ^ row[0]);
            best = max(best, ++cnt[key]);
        }
        return best;
    }
};
// ---- tests ----
int brute(vector<vector<int>> g) {
    int m = g.size(), n = g[0].size(), best = 0;
    for (int mask = 0; mask < (1 << n); mask++) {
        int c = 0;
        for (int i = 0; i < m; i++) {
            bool same = true;
            for (int j = 1; j < n; j++) if ((g[i][j] ^ (mask >> j & 1)) != (g[i][0] ^ (mask & 1))) same = false;
            c += same;
        }
        best = max(best, c);
    }
    return best;
}
int main() {
    bool ok = true;
    auto chk = [&](vector<vector<int>> g, int want, const char* tag) {
        int r = Solution().maxEqualRowsAfterFlips(g);
        if (r != want) { ok = false; cout << "FAIL 1072 " << tag << " got " << r << "\n"; }
    };
    chk({{0,1},{1,1}}, 1, "ex1");
    chk({{0,1},{1,0}}, 2, "ex2");
    chk({{0,0,0},{0,0,1},{1,1,0}}, 2, "ex3");
    mt19937 rng(9);
    for (int it = 0; it < 400 && ok; it++) {
        int m = 1 + rng() % 6, n = 1 + rng() % 5;
        vector<vector<int>> g(m, vector<int>(n));
        for (auto& r : g) for (auto& x : r) x = rng() % 2;
        chk(g, brute(g), "brute");
    }
    cout << (ok ? "OK 1072" : "FAIL 1072") << "\n";
}
