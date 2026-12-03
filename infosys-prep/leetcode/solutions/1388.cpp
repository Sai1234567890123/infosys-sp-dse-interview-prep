// LC 1388 Pizza With 3n Slices
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // best sum of exactly k pairwise non-adjacent picks from a[l..r] (a straight line, not a circle)
    int best(const vector<int>& a, int l, int r, int k) {
        int m = r - l + 1;
        // dp[i][j] = max sum using the first i slices of the range, picking j of them
        vector<vector<int>> dp(m + 1, vector<int>(k + 1, INT_MIN / 2));
        for (int i = 0; i <= m; i++) dp[i][0] = 0;
        for (int i = 1; i <= m; i++)
            for (int j = 1; j <= k; j++) {
                int take = (i >= 2 ? dp[i - 2][j - 1] : (j == 1 ? 0 : INT_MIN / 2)) + a[l + i - 1];
                dp[i][j] = max(dp[i - 1][j], take);   // skip slice i, or take it (then i-1 is skipped)
            }
        return dp[m][k];
    }
public:
    int maxSizeSlices(vector<int>& slices) {
        int n = slices.size(), k = n / 3;
        // any k non-adjacent slices on the circle can be achieved; first and last are adjacent,
        // so solve twice: without the last slice, and without the first slice
        return max(best(slices, 0, n - 2, k), best(slices, 1, n - 1, k));
    }
};
// ---- tests ----
int game(vector<int> a) { // simulate: you pick slice i, the two neighbours go to friends
    if (a.empty()) return 0;
    int n = a.size(), res = 0;
    for (int i = 0; i < n; i++) {
        vector<int> b;
        for (int j = 0; j < n; j++) if (j != i && j != (i + 1) % n && j != (i + n - 1) % n) b.push_back(a[j]);
        // keep circular order starting after i+1
        vector<int> c;
        for (int d = 2; d <= n - 2; d++) c.push_back(a[(i + d) % n]);
        res = max(res, a[i] + game(c));
    }
    return res;
}
int main() {
    bool ok = true;
    vector<vector<int>> in = {{1,2,3,4,5,6},{8,9,8,6,1,1}}; vector<int> out = {10,16};
    for (int i = 0; i < 2; i++) if (Solution().maxSizeSlices(in[i]) != out[i]) { ok = false; cout << "FAIL 1388 ex" << i + 1 << "\n"; }
    mt19937 rng(2);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 3 * (rng() % 3 + 1); vector<int> a(n); for (auto& x : a) x = rng() % 20 + 1;
        if (Solution().maxSizeSlices(a) != game(a)) { ok = false; cout << "FAIL 1388 brute\n"; }
    }
    if (ok) cout << "OK 1388\n";
}
