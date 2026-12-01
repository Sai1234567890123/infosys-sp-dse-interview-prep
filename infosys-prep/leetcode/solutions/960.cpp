// LC 960 Delete Columns to Make Sorted III
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minDeletionSize(vector<string>& strs) {
        int m = strs[0].size();
        // keep the longest chain of columns i < j with strs[r][i] <= strs[r][j] in EVERY row (LIS on columns)
        vector<int> dp(m, 1);                          // dp[j] = longest kept chain ending at column j
        for (int j = 0; j < m; j++)
            for (int i = 0; i < j; i++) {
                bool fits = true;
                for (auto& s : strs) if (s[i] > s[j]) { fits = false; break; }
                if (fits) dp[j] = max(dp[j], dp[i] + 1);
            }
        return m - *max_element(dp.begin(), dp.end());
    }
};
// ---- tests ----
int brute(vector<string>& strs) {
    int m = strs[0].size(), best = m;
    for (int mask = 0; mask < (1 << m); mask++) { bool g = true;
        for (auto& s : strs) { int prev = -1; for (int j = 0; j < m; j++) if (mask >> j & 1) { if (prev >= 0 && s[prev] > s[j]) g = false; prev = j; } }
        if (g) best = min(best, m - __builtin_popcount(mask)); }
    return best;
}
int main() {
    bool ok = true; Solution s;
    vector<string> a = {"babca","bbazb"}, b = {"edcba"}, c = {"ghi","def","abc"};
    ok &= s.minDeletionSize(a) == 3; ok &= s.minDeletionSize(b) == 4; ok &= s.minDeletionSize(c) == 0;
    mt19937 rng(24);
    for (int it = 0; it < 400; it++) {
        int n = rng() % 3 + 1, m = rng() % 8 + 1; vector<string> v(n); for (auto& x : v) for (int j = 0; j < m; j++) x += char('a' + rng() % 4);
        if (s.minDeletionSize(v) != brute(v)) ok = false;
    }
    cout << (ok ? "OK 960" : "FAIL 960") << endl;
}
