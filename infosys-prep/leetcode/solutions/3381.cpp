// LC 3381 Maximum Subarray Sum With Length Divisible by K
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long maxSubarraySum(vector<int>& nums, int k) {
        int n = nums.size();
        // length j - i divisible by k  <=>  i and j have the same remainder mod k (prefix indices)
        vector<long long> minPre(k, LLONG_MAX);
        minPre[0] = 0;                               // prefix index 0, sum 0
        long long pre = 0, best = LLONG_MIN;
        for (int j = 1; j <= n; j++) {
            pre += nums[j - 1];
            int r = j % k;
            if (minPre[r] != LLONG_MAX) best = max(best, pre - minPre[r]);
            minPre[r] = min(minPre[r], pre);
        }
        return best;
    }
};
// ---- tests ----
int main() {
    Solution sol; bool ok = true;
    vector<int> a = {1,2}, b = {-1,-2,-3,-4,-5}, c = {-5,1,2,-3,4};
    ok &= sol.maxSubarraySum(a, 1) == 3;
    ok &= sol.maxSubarraySum(b, 4) == -10;
    ok &= sol.maxSubarraySum(c, 2) == 4;
    mt19937 rng(36);
    for (int t = 0; t < 400 && ok; t++) {
        int n = rng() % 12 + 1, k = rng() % n + 1; vector<int> v(n); for (int& x : v) x = (int)(rng() % 21) - 10;
        long long best = LLONG_MIN;
        for (int i = 0; i < n; i++) { long long s = 0; for (int j = i; j < n; j++) { s += v[j]; if ((j - i + 1) % k == 0) best = max(best, s); } }
        if (sol.maxSubarraySum(v, k) != best) ok = false;
    }
    puts(ok ? "OK 3381" : "FAIL 3381");
}
