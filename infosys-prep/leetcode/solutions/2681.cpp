// LC 2681 Power of Heroes
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int sumOfPower(vector<int>& nums) {
        const long long MOD = 1e9 + 7;
        sort(nums.begin(), nums.end());     // a group's power depends only on its min and max
        long long ans = 0;
        long long s = 0;   // sum over i < j of nums[i] * 2^(j-1-i): mins of groups whose max is nums[j], excluding {nums[j]} alone
        for (long long x : nums) {
            long long sq = x % MOD * (x % MOD) % MOD;
            ans = (ans + sq * ((x + s) % MOD)) % MOD;   // max = x; min = x itself or some earlier element
            s = (2 * s + x) % MOD;                       // every old term gains a free middle element (x)
        }
        return (int)ans;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<int> a{2,1,4}; ok &= Solution().sumOfPower(a) == 141; }
    { vector<int> a{1,1,1}; ok &= Solution().sumOfPower(a) == 7; }
    if (!ok) { cout << "FAIL 2681 examples\n"; return 0; }
    mt19937 rng(137); const long long MOD = 1e9 + 7;
    for (int it = 0; it < 400; it++) {
        int n = 1 + rng() % 12; vector<int> a(n); for (auto& x : a) x = 1 + rng() % (it % 2 ? 20 : 1000000000);
        long long c = 0;
        for (int mask = 1; mask < (1 << n); mask++) { long long mn = LLONG_MAX, mx = 0;
            for (int i = 0; i < n; i++) if (mask >> i & 1) { mn = min(mn, (long long)a[i]); mx = max(mx, (long long)a[i]); }
            c = (c + mx % MOD * mx % MOD * (mn % MOD)) % MOD; }
        vector<int> b = a;
        if (Solution().sumOfPower(b) != c) { cout << "FAIL 2681 brute\n"; return 0; }
    }
    cout << "OK 2681\n";
}
