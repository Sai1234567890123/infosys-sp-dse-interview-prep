// LC 1727 Largest Submatrix With Rearrangements
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int largestSubmatrix(vector<vector<int>>& matrix) {
        int m = matrix.size(), n = matrix[0].size(), best = 0;
        vector<int> h(n, 0);                       // h[j] = run of consecutive 1s ending at this row in column j
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) h[j] = matrix[i][j] ? h[j] + 1 : 0;
            vector<int> s = h;
            sort(s.rbegin(), s.rend());            // tallest columns first (columns can be reordered)
            for (int j = 0; j < n; j++)            // use the j+1 tallest columns: height limited by s[j]
                best = max(best, s[j] * (j + 1));
        }
        return best;
    }
};
// ---- tests ----
int rectBrute(const vector<vector<int>>& g) {
    int m = g.size(), n = g[0].size(), best = 0;
    for (int r1 = 0; r1 < m; r1++) for (int r2 = r1; r2 < m; r2++)
        for (int c1 = 0; c1 < n; c1++) for (int c2 = c1; c2 < n; c2++) {
            bool all = true;
            for (int r = r1; r <= r2 && all; r++) for (int c = c1; c <= c2; c++) if (!g[r][c]) { all = false; break; }
            if (all) best = max(best, (r2 - r1 + 1) * (c2 - c1 + 1));
        }
    return best;
}
int brute(vector<vector<int>> g) {
    int m = g.size(), n = g[0].size(), best = 0;
    vector<int> p(n); iota(p.begin(), p.end(), 0);
    do {
        vector<vector<int>> h(m, vector<int>(n));
        for (int i = 0; i < m; i++) for (int j = 0; j < n; j++) h[i][j] = g[i][p[j]];
        best = max(best, rectBrute(h));
    } while (next_permutation(p.begin(), p.end()));
    return best;
}
int main() {
    bool ok = true;
    auto chk = [&](vector<vector<int>> g, int exp) { int r = Solution().largestSubmatrix(g); if (r != exp) { ok = false; cout << "got " << r << " exp " << exp << "\n"; } };
    chk({{0,0,1},{1,1,1},{1,0,1}}, 4);
    chk({{1,0,1,0,1}}, 3);
    chk({{1,1,0},{1,0,1}}, 2);
    mt19937 rng(3);
    for (int it = 0; it < 300 && ok; it++) {
        int m = 1 + rng() % 4, n = 1 + rng() % 5;
        vector<vector<int>> g(m, vector<int>(n)); for (auto &r : g) for (auto &x : r) x = rng() % 3 != 0;
        int e = brute(g); chk(g, e);
    }
    cout << (ok ? "OK 1727" : "FAIL 1727") << "\n";
}
