// LC 790 Domino and Tromino Tiling
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int numTilings(int n) {
        const long long MOD = 1e9 + 7;
        // full[i] = ways to tile columns 1..i completely
        // part[i] = ways to tile columns 1..i-1 completely plus exactly one cell of column i (top; bottom is symmetric)
        vector<long long> full(n + 1, 0), part(n + 1, 0);
        full[0] = 1; full[1] = 1;
        for (int i = 2; i <= n; i++) {
            // last piece: vertical domino | two horizontal dominoes | L tromino closing a top or bottom partial
            full[i] = (full[i - 1] + full[i - 2] + 2 * part[i - 1]) % MOD;
            // partial ends with: L tromino on top of full[i-2] | horizontal domino extending part[i-1]
            part[i] = (full[i - 2] + part[i - 1]) % MOD;
        }
        return (int)full[n];
    }
};
// ---- tests ----
// brute: profile DP over columns by exhaustive placement (independent of the recurrence above)
long long bruteCount(int n) {
    // cells (r,c), r in {0,1}; fill the first empty cell in column-major order with every piece that fits
    vector<vector<int>> g(2, vector<int>(n, 0));
    function<long long()> go = [&]() -> long long {
        int fr = -1, fc = -1;
        for (int c = 0; c < n && fr < 0; c++) for (int r = 0; r < 2; r++) if (!g[r][c]) { fr = r; fc = c; break; }
        if (fr < 0) return 1;
        // every domino / tromino orientation as offsets from its first empty cell (column-major)
        long long tot = 0;
        set<vector<pair<int,int>>> seen;
        vector<vector<pair<int,int>>> all = { {{0,0},{1,0}}, {{0,0},{0,1}}, {{0,0},{1,0},{0,1}}, {{0,0},{1,0},{1,1}}, {{0,0},{0,1},{1,1}}, {{0,0},{0,1},{-1,1}} };
        for (auto &sh : all) {
            vector<pair<int,int>> cells; bool fit = true;
            for (auto &d : sh) { int r = fr + d.first, c = fc + d.second; if (r < 0 || r > 1 || c >= n || g[r][c]) { fit = false; break; } cells.push_back({r, c}); }
            if (!fit) continue;
            sort(cells.begin(), cells.end()); if (!seen.insert(cells).second) continue;
            for (auto &p : cells) g[p.first][p.second] = 1;
            tot += go();
            for (auto &p : cells) g[p.first][p.second] = 0;
        }
        return tot;
    };
    return go();
}
int main() {
    bool ok = true;
    ok &= Solution().numTilings(3) == 5;
    ok &= Solution().numTilings(1) == 1;
    for (int n = 1; n <= 10 && ok; n++) if (Solution().numTilings(n) != bruteCount(n)) { ok = false; cout << "mismatch n=" << n << "\n"; }
    cout << (ok ? "OK 790" : "FAIL 790") << "\n";
}
