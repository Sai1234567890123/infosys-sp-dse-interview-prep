// LC 1655 Distribute Repeating Integers
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool canDistribute(vector<int>& nums, vector<int>& quantity) {
        unordered_map<int, int> freq;
        for (int x : nums) freq[x]++;
        vector<int> cnt;                              // only the counts matter (at most 50 values)
        for (auto& [v, c] : freq) cnt.push_back(c);
        int m = quantity.size(), full = (1 << m) - 1;
        vector<int> need(1 << m, 0);                  // need[s] = total quantity of customers in s
        for (int s = 1; s <= full; s++) need[s] = need[s & (s - 1)] + quantity[__builtin_ctz(s)];
        vector<char> dp(1 << m, 0);                   // dp[mask]: values seen so far can serve customers in mask
        dp[0] = 1;
        for (int c : cnt) {
            vector<char> nd = dp;
            for (int mask = 1; mask <= full; mask++) {
                if (nd[mask]) continue;
                // this value serves a group s (one value per customer), earlier values serve the rest
                for (int s = mask; s > 0; s = (s - 1) & mask)
                    if (need[s] <= c && dp[mask ^ s]) { nd[mask] = 1; break; }
            }
            dp = nd;
        }
        return dp[full];
    }
};
// ---- tests ----
bool brute(vector<int>& cnt, vector<int>& q, int i) {
    if (i == (int)q.size()) return true;
    for (auto& c : cnt) if (c >= q[i]) { c -= q[i]; bool ok = brute(cnt, q, i + 1); c += q[i]; if (ok) return true; }
    return false;
}
int main() {
    bool good = true;
    auto check = [&](vector<int> nums, vector<int> q, bool exp) {
        bool got = Solution().canDistribute(nums, q);
        if (got != exp) { good = false; printf("FAIL 1655 got %d exp %d\n", got, exp); }
    };
    check({1,2,3,4}, {2}, false);
    check({1,2,3,3}, {2}, true);
    check({1,1,2,2}, {2,2}, true);
    mt19937 rng(48);
    for (int t = 0; t < 400 && good; t++) {
        int n = 1 + rng() % 15, m = 1 + rng() % 5;
        vector<int> nums(n), q(m);
        for (auto& x : nums) x = 1 + rng() % 4;
        for (auto& x : q) x = 1 + rng() % 5;
        map<int,int> f; for (int x : nums) f[x]++;
        vector<int> cnt; for (auto& [a, b] : f) cnt.push_back(b);
        check(nums, q, brute(cnt, q, 0));
    }
    if (good) puts("OK 1655");
}
