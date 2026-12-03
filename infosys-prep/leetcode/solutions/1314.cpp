// LC 1314 Matrix Block Sum
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<vector<int>> matrixBlockSum(vector<vector<int>>& mat, int k) {
        int m = mat.size(), n = mat[0].size();
        vector<vector<int>> P(m + 1, vector<int>(n + 1, 0));   // P[i][j] = sum of mat[0..i-1][0..j-1]
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++)
                P[i + 1][j + 1] = mat[i][j] + P[i][j + 1] + P[i + 1][j] - P[i][j];
        vector<vector<int>> ans(m, vector<int>(n));
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++) {
                // clamp the block to the matrix, then inclusion-exclusion on the prefix table
                int r1 = max(0, i - k), c1 = max(0, j - k);
                int r2 = min(m - 1, i + k), c2 = min(n - 1, j + k);
                ans[i][j] = P[r2 + 1][c2 + 1] - P[r1][c2 + 1] - P[r2 + 1][c1] + P[r1][c1];
            }
        return ans;
    }
};
// ---- tests ----
vector<vector<int>> brute(const vector<vector<int>>& a, int k) {
    int m = a.size(), n = a[0].size(); vector<vector<int>> r(m, vector<int>(n, 0));
    for (int i = 0; i < m; i++) for (int j = 0; j < n; j++) for (int x = 0; x < m; x++) for (int y = 0; y < n; y++) if (abs(x - i) <= k && abs(y - j) <= k) r[i][j] += a[x][y];
    return r;
}
int main() {
    bool ok = true;
    { vector<vector<int>> a{{1,2,3},{4,5,6},{7,8,9}}; ok &= Solution().matrixBlockSum(a, 1) == vector<vector<int>>{{12,21,16},{27,45,33},{24,39,28}}; }
    { vector<vector<int>> a{{1,2,3},{4,5,6},{7,8,9}}; ok &= Solution().matrixBlockSum(a, 2) == vector<vector<int>>{{45,45,45},{45,45,45},{45,45,45}}; }
    mt19937 rng(43);
    for (int it = 0; it < 300 && ok; it++) {
        int m = 1 + rng() % 6, n = 1 + rng() % 6, k = 1 + rng() % 4; vector<vector<int>> a(m, vector<int>(n)); for (auto &r : a) for (auto &x : r) x = 1 + rng() % 100;
        if (Solution().matrixBlockSum(a, k) != brute(a, k)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 1314" : "FAIL 1314") << "\n";
}
