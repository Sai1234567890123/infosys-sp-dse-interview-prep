// LC 1536 Minimum Swaps to Arrange a Binary Grid
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minSwaps(vector<vector<int>>& grid) {
        int n = grid.size();
        vector<int> zeros(n);                  // trailing zeros of each row
        for (int i = 0; i < n; i++) {
            int z = 0;
            for (int j = n - 1; j >= 0 && grid[i][j] == 0; j--) z++;
            zeros[i] = z;
        }
        int swaps = 0;
        for (int i = 0; i < n; i++) {
            int need = n - 1 - i;              // row i needs at least this many trailing zeros
            int j = i;
            while (j < n && zeros[j] < need) j++;   // nearest row that qualifies
            if (j == n) return -1;
            for (int k = j; k > i; k--) swap(zeros[k], zeros[k - 1]);   // bubble it up, order of others kept
            swaps += j - i;
        }
        return swaps;
    }
};
// ---- tests ----
int brute(const vector<vector<int>>& g) {
    // BFS over row permutations with adjacent swaps
    int n = g.size(); vector<int> p(n); iota(p.begin(), p.end(), 0);
    auto good = [&](const vector<int>& q) { for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) if (g[q[i]][j]) return false; return true; };
    map<vector<int>, int> d; queue<vector<int>> qu; d[p] = 0; qu.push(p);
    while (!qu.empty()) {
        auto q = qu.front(); qu.pop();
        if (good(q)) return d[q];
        for (int i = 0; i + 1 < n; i++) { auto r = q; swap(r[i], r[i + 1]); if (!d.count(r)) { d[r] = d[q] + 1; qu.push(r); } }
    }
    return -1;
}
int main() {
    bool ok = true;
    { vector<vector<int>> g{{0,0,1},{1,1,0},{1,0,0}}; ok &= Solution().minSwaps(g) == 3; }
    { vector<vector<int>> g{{0,1,1,0},{0,1,1,0},{0,1,1,0},{0,1,1,0}}; ok &= Solution().minSwaps(g) == -1; }
    { vector<vector<int>> g{{1,0,0},{1,1,0},{1,1,1}}; ok &= Solution().minSwaps(g) == 0; }
    mt19937 rng(8);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 5; vector<vector<int>> g(n, vector<int>(n));
        for (auto& r : g) { int z = rng() % (n + 1); for (int j = 0; j < n; j++) r[j] = j >= n - z ? 0 : (int)(rng() % 2); if (z < n) r[n - 1 - z] = 1; }
        if (Solution().minSwaps(g) != brute(g)) ok = false;
    }
    cout << (ok ? "OK 1536" : "FAIL 1536") << "\n";
}
