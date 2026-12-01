// LC 1027 Longest Arithmetic Subsequence
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int longestArithSeqLength(vector<int>& nums) {
        int n = nums.size(), best = 2;
        // dp[i][d+500] = length of the longest arithmetic subsequence ending at i with difference d
        vector<vector<short>> dp(n, vector<short>(1001, 0));
        for (int i = 1; i < n; i++)
            for (int j = 0; j < i; j++) {
                int d = nums[i] - nums[j] + 500;             // shift so the index is non-negative
                int len = dp[j][d] ? dp[j][d] + 1 : 2;       // extend chain ending at j, or start pair (j,i)
                if (len > dp[i][d]) dp[i][d] = len;
                best = max(best, len);
            }
        return best;
    }
};
// ---- tests ----
int brute(const vector<int> &a) {   // fix the first two terms, then extend greedily (earliest next match)
    int n = a.size(), best = 2;
    for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) {
        int d = a[j] - a[i], last = a[j], len = 2;
        for (int k = j + 1; k < n; k++) if (a[k] == last + d) { last = a[k]; len++; }
        best = max(best, len);
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{3,6,9,12}; ok &= Solution().longestArithSeqLength(a) == 4; }
    { vector<int> a{9,4,7,2,10}; ok &= Solution().longestArithSeqLength(a) == 3; }
    { vector<int> a{20,1,15,3,10,5,8}; ok &= Solution().longestArithSeqLength(a) == 4; }
    mt19937 rng(1027);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 2 + rng() % 12; vector<int> a(n); for (auto &x : a) x = rng() % 10;
        if (Solution().longestArithSeqLength(a) != brute(a)) { ok = false; cout << "FAIL 1027 brute\n"; }
    }
    cout << (ok ? "OK 1027" : "FAIL 1027") << "\n";
}
