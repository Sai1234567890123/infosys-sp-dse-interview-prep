// LC 2547 Minimum Cost to Split an Array
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minCost(vector<int>& nums, int k) {
        int n = nums.size();
        vector<long long> dp(n + 1, LLONG_MAX);       // dp[i] = min cost to split nums[0..i-1]
        dp[0] = 0;
        for (int i = 1; i <= n; i++) {
            vector<int> cnt(n, 0);
            int trimmed = 0;                           // length of trimmed(nums[j..i-1])
            for (int j = i - 1; j >= 0; j--) {         // extend the last subarray to the left
                int c = ++cnt[nums[j]];
                if (c == 2) trimmed += 2;              // value stops being unique: both copies count
                else if (c > 2) trimmed += 1;
                dp[i] = min(dp[i], dp[j] + k + trimmed);
            }
        }
        return (int)dp[n];
    }
};
// ---- tests ----
long long brute(const vector<int>& a, int k) {
    int n = a.size(); long long best = LLONG_MAX;
    for (int m = 0; m < (1 << (n - 1)); m++) {        // bit i set = cut after index i
        long long cost = 0; int st = 0;
        for (int i = 0; i < n; i++) if (i == n - 1 || (m >> i & 1)) {
            map<int,int> c; for (int j = st; j <= i; j++) c[a[j]]++;
            int tr = 0; for (auto& [v, f] : c) if (f > 1) tr += f;
            cost += k + tr; st = i + 1;
        }
        best = min(best, cost);
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{1,2,1,2,1,3,3}; ok &= Solution().minCost(a, 2) == 8; }
    { vector<int> a{1,2,1,2,1}; ok &= Solution().minCost(a, 2) == 6; }
    { vector<int> a{1,2,1,2,1}; ok &= Solution().minCost(a, 5) == 10; }
    mt19937 rng(43);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 10; vector<int> a(n); for (auto& v : a) v = rng() % min(n, 4);
        int k = 1 + rng() % 5;
        if (Solution().minCost(a, k) != brute(a, k)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 2547" : "FAIL 2547") << "\n";
}
