// LC 2875 Minimum Size Subarray in Infinite Array
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minSizeSubarray(vector<int>& nums, int target) {
        int n = nums.size();
        long long total = accumulate(nums.begin(), nums.end(), 0LL);
        long long full = target / total;            // whole copies of nums we must take
        long long rem = target % total;             // still needed, rem < total
        if (rem == 0) return full * n;
        // shortest window with sum rem in nums+nums (a window of the remainder never needs more than n elements)
        long long sum = 0; int best = INT_MAX, l = 0;
        for (int r = 0; r < 2 * n; r++) {
            sum += nums[r % n];
            while (sum > rem) sum -= nums[(l++) % n];   // all values positive: shrink from left
            if (sum == rem) best = min(best, r - l + 1);
        }
        return best == INT_MAX ? -1 : full * n + best;
    }
};
// ---- tests ----
int brute(vector<int>& v, int target) {
    int n = v.size(), best = INT_MAX;
    for (int s = 0; s < n; s++) { long long sum = 0; for (int len = 1; sum < target; len++) { sum += v[(s + len - 1) % n]; if (sum == target) best = min(best, len); } }
    return best == INT_MAX ? -1 : best;
}
int main() {
    Solution sol; bool ok = true;
    vector<int> a = {1,2,3}, b = {1,1,1,2,3}, c = {2,4,6,8};
    ok &= sol.minSizeSubarray(a, 5) == 2;
    ok &= sol.minSizeSubarray(b, 4) == 2;
    ok &= sol.minSizeSubarray(c, 3) == -1;
    mt19937 rng(46);
    for (int t = 0; t < 400 && ok; t++) {
        int n = rng() % 6 + 1, tg = rng() % 60 + 1; vector<int> v(n); for (int& x : v) x = rng() % 7 + 1;
        if (sol.minSizeSubarray(v, tg) != brute(v, tg)) ok = false;
    }
    puts(ok ? "OK 2875" : "FAIL 2875");
}
