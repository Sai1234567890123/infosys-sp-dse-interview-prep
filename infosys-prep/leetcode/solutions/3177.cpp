// LC 3177 Find the Maximum Length of a Good Subsequence II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maximumLength(vector<int>& nums, int k) {
        // dp[x][j] = longest good subsequence ending with value x using at most j changes
        unordered_map<int, vector<int>> dp;
        vector<int> best(k + 1, 0);              // best[j] = max over all x of dp[x][j]
        for (int x : nums) {
            auto& d = dp[x];
            if (d.empty()) d.assign(k + 1, 0);
            for (int j = k; j >= 0; j--) {       // descending j: best[j-1] still excludes this element
                int extendSame = d[j] + 1;                         // previous value is also x: no change
                int switchIn = j > 0 ? best[j - 1] + 1 : 0;        // previous value differs: one change
                d[j] = max(extendSame, switchIn);
                best[j] = max(best[j], d[j]);
            }
        }
        return best[k];
    }
};
// ---- tests ----
int brute(const vector<int>& a, int k) {
    int n = a.size(), best = 0;
    for (int m = 1; m < (1 << n); m++) {
        int prev = -1, ch = 0, len = 0;
        for (int i = 0; i < n; i++) if (m >> i & 1) { if (len && a[i] != prev) ch++; prev = a[i]; len++; }
        if (ch <= k) best = max(best, len);
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{1,2,1,1,3}; ok &= Solution().maximumLength(a, 2) == 4; }
    { vector<int> a{1,2,3,4,5,1}; ok &= Solution().maximumLength(a, 0) == 2; }
    mt19937 rng(101);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 12, k = rng() % (n + 1); vector<int> a(n); for (auto &x : a) x = 1 + rng() % 4;
        if (Solution().maximumLength(a, k) != brute(a, k)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 3177" : "FAIL 3177") << "\n";
}
