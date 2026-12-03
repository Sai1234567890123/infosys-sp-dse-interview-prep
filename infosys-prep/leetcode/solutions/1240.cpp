// LC 1240 Tiling a Rectangle with the Fewest Squares
#include <bits/stdc++.h>
using namespace std;
class Solution {
    int n, m, best;
    vector<int> h;                      // h[c] = filled height of column c (skyline)
    void dfs(int used) {
        if (used >= best) return;       // cannot beat the best found so far
        // find the lowest, leftmost unfilled column
        int c = min_element(h.begin(), h.end()) - h.begin();
        if (h[c] == n) { best = used; return; }   // everything filled
        // widest square that fits: same height run to the right, and not above the top
        int w = 0;
        while (c + w < m && h[c + w] == h[c]) w++;
        int maxSide = min(w, n - h[c]);
        for (int side = maxSide; side >= 1; side--) {   // try big squares first
            for (int j = c; j < c + side; j++) h[j] += side;
            dfs(used + 1);
            for (int j = c; j < c + side; j++) h[j] -= side;
        }
    }
public:
    int tilingRectangle(int n, int m) {
        this->n = n; this->m = m;
        best = n * m;                   // all 1x1 squares
        h.assign(m, 0);
        dfs(0);
        return best;
    }
};
// ---- tests ----
int guillotine(int n, int m) {          // only straight cuts: an upper bound on the true answer
    vector<vector<int>> g(n + 1, vector<int>(m + 1, 0));
    for (int a = 1; a <= n; a++) for (int b = 1; b <= m; b++) {
        if (a == b) { g[a][b] = 1; continue; }
        int r = INT_MAX;
        for (int x = 1; x < a; x++) r = min(r, g[x][b] + g[a - x][b]);
        for (int y = 1; y < b; y++) r = min(r, g[a][y] + g[a][b - y]);
        g[a][b] = r;
    }
    return g[n][m];
}
int main() {
    bool ok = true;
    ok &= Solution().tilingRectangle(2, 3) == 3;
    ok &= Solution().tilingRectangle(5, 8) == 5;
    ok &= Solution().tilingRectangle(11, 13) == 6;
    if (!ok) cout << "FAIL 1240 examples\n";
    // sanity on all sizes: symmetric, never worse than guillotine cuts, and square = 1
    for (int a = 1; a <= 13 && ok; a++) for (int b = a; b <= 13 && ok; b++) {
        int x = Solution().tilingRectangle(a, b), y = Solution().tilingRectangle(b, a);
        if (x != y || x > guillotine(a, b) || (a == b && x != 1)) { ok = false; cout << "FAIL 1240 sanity " << a << " " << b << "\n"; }
    }
    cout << (ok ? "OK 1240" : "FAIL 1240") << "\n";
}
