// LC 891 Sum of Subsequence Widths
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int sumSubseqWidths(vector<int>& nums) {
        const long long MOD = 1e9 + 7;
        sort(nums.begin(), nums.end());   // order does not matter for max/min of a subset
        int n = nums.size();
        vector<long long> pw(n, 1);
        for (int i = 1; i < n; i++) pw[i] = pw[i - 1] * 2 % MOD;
        long long ans = 0;
        // after sorting, nums[i] is the max of 2^i subsets and the min of 2^(n-1-i) subsets
        for (int i = 0; i < n; i++)
            ans = (ans + nums[i] * (pw[i] - pw[n - 1 - i] + MOD)) % MOD;
        return ans;
    }
};
// ---- tests ----
long long brute(vector<int> a) {
    int n = a.size(); long long s = 0;
    for (int m = 1; m < (1 << n); m++) { int mx = INT_MIN, mn = INT_MAX; for (int i = 0; i < n; i++) if (m >> i & 1) { mx = max(mx, a[i]); mn = min(mn, a[i]); } s += mx - mn; }
    return s % 1000000007;
}
int main() {
    bool ok = true;
    {
        vector<int> a = {2,1,3}; if (Solution().sumSubseqWidths(a) != 6) { ok = false; cout << "FAIL 891 ex1\n"; }
    }
    {
        vector<int> a = {2}; if (Solution().sumSubseqWidths(a) != 0) { ok = false; cout << "FAIL 891 ex2\n"; }
    }
    mt19937 rng(23);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 12 + 1; vector<int> a(n); for (auto& x : a) x = rng() % 100000 + 1;
        vector<int> c = a;
        if (Solution().sumSubseqWidths(c) != brute(a)) { ok = false; cout << "FAIL 891 brute\n"; }
    }
    if (ok) cout << "OK 891\n";
}
