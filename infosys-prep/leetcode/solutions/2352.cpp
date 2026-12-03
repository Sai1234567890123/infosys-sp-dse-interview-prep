// LC 2352 Equal Row and Column Pairs
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int equalPairs(vector<vector<int>>& grid) {
        int n = grid.size();
        map<vector<int>, int> rows;                  // how many times each row appears
        for (auto& r : grid) rows[r]++;
        int ans = 0;
        for (int j = 0; j < n; j++) {
            vector<int> col(n);
            for (int i = 0; i < n; i++) col[i] = grid[i][j];
            auto it = rows.find(col);
            if (it != rows.end()) ans += it->second;  // pair this column with every equal row
        }
        return ans;
    }
};
// ---- tests ----
int brute(vector<vector<int>>& g) {
    int n = g.size(), c = 0;
    for (int r = 0; r < n; r++) for (int k = 0; k < n; k++) {
        bool e = true; for (int i = 0; i < n; i++) if (g[r][i] != g[i][k]) e = false;
        c += e;
    }
    return c;
}
int main() {
    bool ok = true;
    auto chk = [&](vector<vector<int>> g, int e) { if (Solution().equalPairs(g) != e) ok = false, cout << "FAIL 2352 ex\n"; };
    chk({{3,2,1},{1,7,6},{2,7,7}}, 1); chk({{3,1,2,2},{1,4,4,5},{2,4,2,2},{2,4,2,2}}, 3);
    mt19937 rng(6);
    for (int t = 0; t < 300; t++) {
        int n = rng() % 4 + 1; vector<vector<int>> g(n, vector<int>(n)); for (auto& r : g) for (auto& x : r) x = rng() % 2 + 1;
        if (Solution().equalPairs(g) != brute(g)) { ok = false; cout << "FAIL 2352 brute\n"; break; }
    }
    if (ok) cout << "OK 2352\n";
}
