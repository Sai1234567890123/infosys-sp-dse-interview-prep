// LC 3176 Find the Maximum Length of a Good Subsequence I
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maximumLength(vector<int>& nums, int k) {
        // dp[v][j] = longest good subsequence ending with value v that uses at most j changes
        unordered_map<int, vector<int>> dp;
        vector<int> best(k + 1, 0);               // best[j] = max over all end values
        for (int x : nums) {
            auto& d = dp.try_emplace(x, vector<int>(k + 1, 0)).first->second;
            for (int j = k; j >= 0; j--) {        // descending: best[j-1] is still from before x
                d[j] = d[j] + 1;                  // append x after another x (no new change)
                if (j > 0) d[j] = max(d[j], best[j - 1] + 1);   // append x after a different value
                best[j] = max(best[j], d[j]);
            }
        }
        return best[k];
    }
};
// ---- tests ----
int brute(vector<int>& a, int k) {
    int n = a.size(), res = 0;
    for (int m = 1; m < (1 << n); m++) {
        int prev = -1, ch = 0, len = 0;
        for (int i = 0; i < n; i++) if (m >> i & 1) { if (len && a[i] != prev) ch++; prev = a[i]; len++; }
        if (ch <= k) res = max(res, len);
    }
    return res;
}
int main() {
    bool ok = true;
    { vector<int> a{1,2,1,1,3}; ok &= Solution().maximumLength(a, 2) == 4; }
    { vector<int> a{1,2,3,4,5,1}; ok &= Solution().maximumLength(a, 0) == 2; }
    mt19937 rng(41);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 11; vector<int> a(n); for (auto& x : a) x = 1 + rng() % 4;
        int k = rng() % (min(n, 4) + 1);
        if (Solution().maximumLength(a, k) != brute(a, k)) ok = false;
    }
    cout << (ok ? "OK 3176" : "FAIL 3176") << "\n";
}
