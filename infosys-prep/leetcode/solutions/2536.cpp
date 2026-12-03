// LC 2536 Increment Submatrices by One
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<vector<int>> rangeAddQueries(int n, vector<vector<int>>& queries) {
        vector<vector<int>> d(n + 1, vector<int>(n + 1, 0));   // 2D difference array
        for (auto& q : queries) {
            int r1 = q[0], c1 = q[1], r2 = q[2], c2 = q[3];
            d[r1][c1]++;                // +1 starts at the top-left corner
            d[r1][c2 + 1]--;            // cancel to the right of the block
            d[r2 + 1][c1]--;            // cancel below the block
            d[r2 + 1][c2 + 1]++;        // add back the doubly cancelled corner
        }
        vector<vector<int>> mat(n, vector<int>(n));
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++) {                       // 2D prefix sum turns d into the values
                if (i > 0) d[i][j] += d[i - 1][j];
                if (j > 0) d[i][j] += d[i][j - 1];
                if (i > 0 && j > 0) d[i][j] -= d[i - 1][j - 1];
                mat[i][j] = d[i][j];
            }
        return mat;
    }
};
// ---- tests ----
vector<vector<int>> brute(int n, const vector<vector<int>>& Q) {
    vector<vector<int>> m(n, vector<int>(n, 0));
    for (auto &q : Q) for (int i = q[0]; i <= q[2]; i++) for (int j = q[1]; j <= q[3]; j++) m[i][j]++;
    return m;
}
int main() {
    bool ok = true;
    { vector<vector<int>> q{{1,1,2,2},{0,0,1,1}}; ok &= Solution().rangeAddQueries(3, q) == vector<vector<int>>{{1,1,0},{1,2,1},{0,1,1}}; }
    { vector<vector<int>> q{{0,0,1,1}}; ok &= Solution().rangeAddQueries(2, q) == vector<vector<int>>{{1,1},{1,1}}; }
    mt19937 rng(53);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 1 + rng() % 7, k = 1 + rng() % 8; vector<vector<int>> q;
        for (int t = 0; t < k; t++) { int a = rng() % n, b = rng() % n, c = rng() % n, d = rng() % n; q.push_back({min(a,b), min(c,d), max(a,b), max(c,d)}); }
        if (Solution().rangeAddQueries(n, q) != brute(n, q)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 2536" : "FAIL 2536") << "\n";
}
