// LC 1659 Maximize Grid Happiness
#include <bits/stdc++.h>
using namespace std;
class Solution {
    int m, n, pw;                              // pw = 3^(n-1)
    vector<int> memo;
    // happiness change when two people of types a, b (1 = introvert, 2 = extrovert) become neighbours
    int pairGain(int a, int b) {
        if (!a || !b) return 0;
        int g = 0;
        g += (a == 1) ? -30 : 20;
        g += (b == 1) ? -30 : 20;
        return g;
    }
    // pos = current cell (row-major), prof = types of the last n cells in base 3
    int dfs(int pos, int prof, int in, int ex) {
        if (pos == m * n || (in == 0 && ex == 0)) return 0;
        int key = ((pos * 243 + prof) * 7 + in) * 7 + ex;
        if (memo[key] != INT_MIN) return memo[key];
        int up = prof / pw;                                 // cell directly above (oldest in profile)
        int left = (pos % n) ? prof % 3 : 0;                // cell to the left, if same row
        int base = (prof * 3) % (pw * 3);                   // drop the oldest digit, make room for new
        int best = dfs(pos + 1, base, in, ex);              // leave this cell empty
        if (in > 0)
            best = max(best, 120 + pairGain(1, up) + pairGain(1, left) + dfs(pos + 1, base + 1, in - 1, ex));
        if (ex > 0)
            best = max(best, 40 + pairGain(2, up) + pairGain(2, left) + dfs(pos + 1, base + 2, in, ex - 1));
        return memo[key] = best;
    }
public:
    int getMaxGridHappiness(int m, int n, int introvertsCount, int extrovertsCount) {
        this->m = m; this->n = n;
        pw = 1;
        for (int i = 1; i < n; i++) pw *= 3;
        memo.assign(m * n * 243 * 49, INT_MIN);
        return dfs(0, 0, introvertsCount, extrovertsCount);
    }
};
// ---- tests ----
int brute(int m, int n, int in, int ex) {   // try every assignment of 0/1/2 to all cells
    int cells = m * n, tot = 1, best = 0; for (int i = 0; i < cells; i++) tot *= 3;
    for (int code = 0; code < tot; code++) {
        vector<int> g(cells); int c = code, ci = 0, ce = 0;
        for (int i = 0; i < cells; i++) { g[i] = c % 3; c /= 3; ci += g[i] == 1; ce += g[i] == 2; }
        if (ci > in || ce > ex) continue;
        int h = 0;
        for (int r = 0; r < m; r++) for (int q = 0; q < n; q++) {
            int t = g[r * n + q]; if (!t) continue;
            int nb = 0; int dr[4] = {1,-1,0,0}, dq[4] = {0,0,1,-1};
            for (int d = 0; d < 4; d++) { int a = r + dr[d], b = q + dq[d]; if (a >= 0 && b >= 0 && a < m && b < n && g[a * n + b]) nb++; }
            h += t == 1 ? 120 - 30 * nb : 40 + 20 * nb;
        }
        best = max(best, h);
    }
    return best;
}
int main() {
    bool ok = true;
    if (Solution().getMaxGridHappiness(2, 3, 1, 2) != 240) { ok = false; cout << "FAIL 1659 ex1\n"; }
    if (Solution().getMaxGridHappiness(3, 1, 2, 1) != 260) { ok = false; cout << "FAIL 1659 ex2\n"; }
    if (Solution().getMaxGridHappiness(2, 2, 4, 0) != 240) { ok = false; cout << "FAIL 1659 ex3\n"; }
    mt19937 rng(1659);
    for (int it = 0; it < 200 && ok; it++) {
        int m = rng() % 3 + 1, n = rng() % 3 + 1, in = rng() % (min(m * n, 6) + 1), ex = rng() % (min(m * n, 6) + 1);
        if (Solution().getMaxGridHappiness(m, n, in, ex) != brute(m, n, in, ex)) { ok = false; cout << "FAIL 1659 brute " << m << n << in << ex << "\n"; }
    }
    auto t0 = clock(); Solution().getMaxGridHappiness(5, 5, 6, 6); if (clock() - t0 > 2 * CLOCKS_PER_SEC) { ok = false; cout << "FAIL 1659 slow\n"; }
    if (ok) cout << "OK 1659\n";
}
