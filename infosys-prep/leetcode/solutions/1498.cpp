// LC 1498 Number of Subsequences That Satisfy the Given Sum Condition
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int numSubseq(vector<int>& nums, int target) {
        const int MOD = 1e9 + 7;
        int n = nums.size();
        sort(nums.begin(), nums.end());              // only min and max matter, so order is irrelevant
        vector<int> pw(n, 1);
        for (int i = 1; i < n; i++) pw[i] = pw[i - 1] * 2 % MOD;
        long long ans = 0;
        int l = 0, r = n - 1;
        while (l <= r) {
            if (nums[l] + nums[r] <= target) {
                // nums[l] is the minimum; any subset of nums[l+1..r] may join it
                ans = (ans + pw[r - l]) % MOD;
                l++;
            } else {
                r--;                                 // nums[r] is too big for every remaining minimum
            }
        }
        return (int)ans;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<int> a{3,5,6,7}; ok &= Solution().numSubseq(a, 9) == 4; }
    { vector<int> a{3,3,6,8}; ok &= Solution().numSubseq(a, 10) == 6; }
    { vector<int> a{2,3,3,4,6,7}; ok &= Solution().numSubseq(a, 12) == 61; }
    if (!ok) { cout << "FAIL 1498 examples\n"; return 0; }
    mt19937 rng(109);
    for (int it = 0; it < 500; it++) {
        int n = 1 + rng() % 12; vector<int> a(n); for (auto& x : a) x = 1 + rng() % 10; int t = 1 + rng() % 20;
        long long c = 0;
        for (int mask = 1; mask < (1 << n); mask++) { int mn = INT_MAX, mx = INT_MIN;
            for (int i = 0; i < n; i++) if (mask >> i & 1) { mn = min(mn, a[i]); mx = max(mx, a[i]); }
            c += mn + mx <= t; }
        vector<int> b = a;
        if (Solution().numSubseq(b, t) != c) { cout << "FAIL 1498 brute\n"; return 0; }
    }
    cout << "OK 1498\n";
}
