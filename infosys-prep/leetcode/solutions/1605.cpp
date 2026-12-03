// LC 1605 Find Valid Matrix Given Row and Column Sums
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<vector<int>> restoreMatrix(vector<int>& rowSum, vector<int>& colSum) {
        int m = rowSum.size(), n = colSum.size();
        vector<vector<int>> a(m, vector<int>(n, 0));
        int i = 0, j = 0;
        while (i < m && j < n) {
            int x = min(rowSum[i], colSum[j]);   // largest value cell (i,j) can take
            a[i][j] = x;
            rowSum[i] -= x; colSum[j] -= x;
            if (rowSum[i] == 0) i++;             // row i is finished
            else j++;                            // otherwise column j is finished
        }
        return a;
    }
};
// ---- tests ----
bool valid(vector<int> r, vector<int> c, const vector<vector<int>>& a) {
    if ((int)a.size() != (int)r.size()) return false;
    for (int i = 0; i < (int)r.size(); i++) {
        if ((int)a[i].size() != (int)c.size()) return false;
        long long s = 0; for (int j = 0; j < (int)c.size(); j++) { if (a[i][j] < 0) return false; s += a[i][j]; }
        if (s != r[i]) return false;
    }
    for (int j = 0; j < (int)c.size(); j++) { long long s = 0; for (int i = 0; i < (int)r.size(); i++) s += a[i][j]; if (s != c[j]) return false; }
    return true;
}
int main() {
    bool ok = true;
    { vector<int> r{3,8}, c{4,7}; auto r2 = r, c2 = c; ok &= valid(r, c, Solution().restoreMatrix(r2, c2)); }
    { vector<int> r{5,7,10}, c{8,6,8}; auto r2 = r, c2 = c; ok &= valid(r, c, Solution().restoreMatrix(r2, c2)); }
    mt19937 rng(4);
    for (int it = 0; it < 500 && ok; it++) {
        int m = 1 + rng() % 6, n = 1 + rng() % 6; vector<int> r(m, 0), c(n, 0);
        for (int i = 0; i < m; i++) for (int j = 0; j < n; j++) { int v = rng() % 3 ? 0 : rng() % 10; r[i] += v; c[j] += v; }
        auto r2 = r, c2 = c;
        if (!valid(r, c, Solution().restoreMatrix(r2, c2))) ok = false;
    }
    cout << (ok ? "OK 1605" : "FAIL 1605") << "\n";
}
