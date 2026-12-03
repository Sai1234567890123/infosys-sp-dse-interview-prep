// LC 805 Split Array With Same Average
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool splitArraySameAverage(vector<int>& nums) {
        int n = nums.size(), total = accumulate(nums.begin(), nums.end(), 0);
        if (n == 1) return false;
        // A of size k works iff sum(A) = total * k / n exactly; it suffices to try k <= n/2
        bool any = false;
        for (int k = 1; k <= n / 2; k++) if ((long long)total * k % n == 0) any = true;
        if (!any) return false;
        const int MAXS = 300001;
        vector<bitset<MAXS>> dp(n / 2 + 1);          // dp[k] = set of sums reachable with k elements
        dp[0][0] = 1;
        for (int x : nums)
            for (int k = n / 2; k >= 1; k--) dp[k] |= dp[k - 1] << x;   // 0/1 knapsack, k descending
        for (int k = 1; k <= n / 2; k++)
            if ((long long)total * k % n == 0 && dp[k][(long long)total * k / n]) return true;
        return false;
    }
};
// ---- tests ----
bool brute(vector<int>& v) {
    int n = v.size();
    for (int m = 1; m < (1 << n) - 1; m++) { long long sa = 0, sb = 0; int ca = 0;
        for (int i = 0; i < n; i++) if (m >> i & 1) { sa += v[i]; ca++; } else sb += v[i];
        if (sa * (n - ca) == sb * ca) return true; }
    return false;
}
int main() {
    Solution sol; bool ok = true;
    vector<int> a = {1,2,3,4,5,6,7,8}, b = {3,1};
    ok &= sol.splitArraySameAverage(a) == true;
    ok &= sol.splitArraySameAverage(b) == false;
    mt19937 rng(805);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 10 + 1; vector<int> v(n); for (int& x : v) x = rng() % 20;
        if (sol.splitArraySameAverage(v) != brute(v)) ok = false;
    }
    puts(ok ? "OK 805" : "FAIL 805");
}
