// LC 1292 Maximum Side Length of a Square with Sum Less than or Equal to Threshold
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxSideLength(vector<vector<int>>& mat, int threshold) {
        int m = mat.size(), n = mat[0].size();
        vector<vector<int>> P(m + 1, vector<int>(n + 1, 0));   // 2D prefix sums (max 9e8, fits int)
        int ans = 0;
        for (int i = 1; i <= m; i++)
            for (int j = 1; j <= n; j++) {
                P[i][j] = mat[i - 1][j - 1] + P[i - 1][j] + P[i][j - 1] - P[i - 1][j - 1];
                int k = ans + 1;                         // only a square bigger than the best so far matters
                if (i >= k && j >= k) {
                    int sum = P[i][j] - P[i - k][j] - P[i][j - k] + P[i - k][j - k];
                    if (sum <= threshold) ans = k;       // ans grows by at most 1 per cell, so this is enough
                }
            }
        return ans;
    }
};
// ---- tests ----
int brute(vector<vector<int>> a, int th) {
    int m = a.size(), n = a[0].size(), best = 0;
    for (int k = 1; k <= min(m, n); k++) for (int r = 0; r + k <= m; r++) for (int c = 0; c + k <= n; c++) {
        int s = 0; for (int i = 0; i < k; i++) for (int j = 0; j < k; j++) s += a[r + i][c + j];
        if (s <= th) best = max(best, k);
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<vector<int>> a{{1,1,3,2,4,3,2},{1,1,3,2,4,3,2},{1,1,3,2,4,3,2}}; ok &= Solution().maxSideLength(a, 4) == 2; }
    { vector<vector<int>> a(5, vector<int>(5, 2)); ok &= Solution().maxSideLength(a, 1) == 0; }
    mt19937 rng(15);
    for (int it = 0; it < 400 && ok; it++) {
        int m = 1 + rng() % 7, n = 1 + rng() % 7;
        vector<vector<int>> a(m, vector<int>(n)); for (auto& r : a) for (auto& x : r) x = rng() % 6;
        int th = rng() % 40;
        if (Solution().maxSideLength(a, th) != brute(a, th)) ok = false;
    }
    cout << (ok ? "OK 1292" : "FAIL 1292") << "\n";
}
