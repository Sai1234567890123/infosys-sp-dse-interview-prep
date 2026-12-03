// LC 1770 Maximum Score from Performing Multiplication Operations
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maximumScore(vector<int>& nums, vector<int>& multipliers) {
        int n = nums.size(), m = multipliers.size();
        // after i operations with `left` taken from the front, the back pointer is n-1-(i-left),
        // so (i, left) is the whole state. dp[left] = best score from operation i onward.
        vector<int> dp(m + 1, 0);
        for (int i = m - 1; i >= 0; i--) {
            vector<int> nd(i + 1);
            for (int left = 0; left <= i; left++) {
                int right = n - 1 - (i - left);
                int takeL = multipliers[i] * nums[left] + dp[left + 1];   // front element used
                int takeR = multipliers[i] * nums[right] + dp[left];      // back element used
                nd[left] = max(takeL, takeR);
            }
            dp = nd;
        }
        return dp[0];
    }
};
// ---- tests ----
int brute(const vector<int>& a, const vector<int>& mul) {
    int m = mul.size(), best = INT_MIN;
    for (int mask = 0; mask < (1 << m); mask++) {
        int l = 0, r = a.size() - 1, s = 0;
        for (int i = 0; i < m; i++) s += mul[i] * ((mask >> i & 1) ? a[l++] : a[r--]);
        best = max(best, s);
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{1,2,3}, mu{3,2,1}; ok &= Solution().maximumScore(a, mu) == 14; }
    { vector<int> a{-5,-3,-3,-2,7,1}, mu{-10,-5,3,4,6}; ok &= Solution().maximumScore(a, mu) == 102; }
    mt19937 rng(34);
    for (int it = 0; it < 400 && ok; it++) {
        int m = 1 + rng() % 8, n = m + rng() % 5; vector<int> a(n), mu(m);
        for (auto& x : a) x = (int)(rng() % 21) - 10;
        for (auto& x : mu) x = (int)(rng() % 21) - 10;
        if (Solution().maximumScore(a, mu) != brute(a, mu)) ok = false;
    }
    { vector<int> a(100000, -1000), mu(300, 1000); ok &= Solution().maximumScore(a, mu) == -300000000; }   // max size, big negative
    cout << (ok ? "OK 1770" : "FAIL 1770") << "\n";
}
