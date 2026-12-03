// LC 363 Max Sum of Rectangle No Larger Than K
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxSumSubmatrix(vector<vector<int>>& matrix, int k) {
        int m = matrix.size(), n = matrix[0].size();
        int best = INT_MIN;
        for (int top = 0; top < m; top++) {
            vector<int> colSum(n, 0);                 // column sums of rows top..bottom
            for (int bottom = top; bottom < m; bottom++) {
                for (int j = 0; j < n; j++) colSum[j] += matrix[bottom][j];
                // 1D: best subarray sum <= k. Need prefix P with cur - P <= k, i.e. smallest P >= cur - k
                set<int> prefixes = {0};
                int cur = 0;
                for (int j = 0; j < n; j++) {
                    cur += colSum[j];
                    auto it = prefixes.lower_bound(cur - k);
                    if (it != prefixes.end()) best = max(best, cur - *it);
                    prefixes.insert(cur);
                }
                if (best == k) return k;              // cannot do better
            }
        }
        return best;
    }
};
// ---- tests ----
int brute(vector<vector<int>>& a, int k) {
    int m = a.size(), n = a[0].size(), best = INT_MIN;
    for (int r1 = 0; r1 < m; r1++) for (int r2 = r1; r2 < m; r2++)
        for (int c1 = 0; c1 < n; c1++) for (int c2 = c1; c2 < n; c2++) {
            int s = 0;
            for (int i = r1; i <= r2; i++) for (int j = c1; j <= c2; j++) s += a[i][j];
            if (s <= k) best = max(best, s);
        }
    return best;
}
int main() {
    bool good = true;
    auto check = [&](vector<vector<int>> g, int k, int exp) {
        int got = Solution().maxSumSubmatrix(g, k);
        if (got != exp) { good = false; printf("FAIL 363 got %d exp %d\n", got, exp); }
    };
    check({{1,0,1},{0,-2,3}}, 2, 2);
    check({{2,2,-1}}, 3, 3);
    mt19937 rng(48);
    for (int t = 0; t < 400 && good; t++) {
        int m = 1 + rng() % 5, n = 1 + rng() % 5;
        vector<vector<int>> g(m, vector<int>(n));
        for (auto& r : g) for (auto& x : r) x = (int)(rng() % 21) - 10;
        int mn = INT_MAX; for (auto& r : g) for (int x : r) mn = min(mn, x);
        int k = mn + (int)(rng() % 40);              // guarantees some rectangle has sum <= k
        check(g, k, brute(g, k));
    }
    if (good) puts("OK 363");
}
