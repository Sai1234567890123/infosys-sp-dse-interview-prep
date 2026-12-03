// LC 910 Smallest Range II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int smallestRangeII(vector<int>& nums, int k) {
        sort(nums.begin(), nums.end());
        int n = nums.size();
        int ans = nums[n - 1] - nums[0];          // everyone +k (or everyone -k)
        // optimal: some prefix gets +k, the rest gets -k; try every split point i | i+1
        for (int i = 0; i + 1 < n; i++) {
            int hi = max(nums[n - 1] - k, nums[i] + k);
            int lo = min(nums[0] + k, nums[i + 1] - k);
            ans = min(ans, hi - lo);
        }
        return ans;
    }
};
// ---- tests ----
int brute(const vector<int>& a, int k) {
    int n = a.size(), best = INT_MAX;
    for (int m = 0; m < (1 << n); m++) {
        int mx = INT_MIN, mn = INT_MAX;
        for (int i = 0; i < n; i++) { int v = a[i] + ((m >> i & 1) ? k : -k); mx = max(mx, v); mn = min(mn, v); }
        best = min(best, mx - mn);
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{1}; ok &= Solution().smallestRangeII(a, 0) == 0; }
    { vector<int> a{0,10}; ok &= Solution().smallestRangeII(a, 2) == 6; }
    { vector<int> a{1,3,6}; ok &= Solution().smallestRangeII(a, 3) == 3; }
    mt19937 rng(5);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 9, k = rng() % 8; vector<int> a(n); for (auto &x : a) x = rng() % 20;
        auto c = a;
        if (Solution().smallestRangeII(c, k) != brute(a, k)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 910" : "FAIL 910") << "\n";
}
