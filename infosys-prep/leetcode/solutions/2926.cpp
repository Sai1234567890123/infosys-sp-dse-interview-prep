// LC 2926 Maximum Balanced Subsequence Sum
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long maxBalancedSubsequenceSum(vector<int>& nums) {
        int n = nums.size();
        // balanced  <=>  key[i] = nums[i] - i is non-decreasing along the subsequence
        vector<long long> keys(n);
        for (int i = 0; i < n; i++) keys[i] = (long long)nums[i] - i;
        vector<long long> sorted = keys;
        sort(sorted.begin(), sorted.end());
        sorted.erase(unique(sorted.begin(), sorted.end()), sorted.end());
        int m = sorted.size();
        vector<long long> bit(m + 1, LLONG_MIN);         // Fenwick tree of prefix maxima of dp
        auto update = [&](int i, long long v) { for (; i <= m; i += i & -i) bit[i] = max(bit[i], v); };
        auto query = [&](int i) { long long r = LLONG_MIN; for (; i > 0; i -= i & -i) r = max(r, bit[i]); return r; };
        long long ans = LLONG_MIN;
        for (int i = 0; i < n; i++) {
            int pos = lower_bound(sorted.begin(), sorted.end(), keys[i]) - sorted.begin() + 1;
            long long bestPrev = query(pos);              // best dp[j] with j < i and key[j] <= key[i]
            long long dp = nums[i] + max(0LL, bestPrev == LLONG_MIN ? 0LL : bestPrev);  // extend only if it helps
            update(pos, dp);
            ans = max(ans, dp);
        }
        return ans;
    }
};
// ---- tests ----
long long brute(const vector<int>& a) {
    int n = a.size(); long long best = LLONG_MIN;
    for (int mask = 1; mask < (1 << n); mask++) {
        vector<int> idx; for (int i = 0; i < n; i++) if (mask >> i & 1) idx.push_back(i);
        bool good = true; long long s = 0;
        for (size_t k = 0; k < idx.size(); k++) { s += a[idx[k]]; if (k && a[idx[k]] - a[idx[k - 1]] < idx[k] - idx[k - 1]) good = false; }
        if (good) best = max(best, s);
    }
    return best;
}
int main() {
    bool ok = true;
    vector<vector<int>> in = {{3,3,5,6},{5,-1,-3,8},{-2,-1}}; vector<long long> out = {14,13,-1};
    for (int i = 0; i < 3; i++) if (Solution().maxBalancedSubsequenceSum(in[i]) != out[i]) { ok = false; cout << "FAIL 2926 ex" << i + 1 << "\n"; }
    mt19937 rng(2926);
    for (int it = 0; it < 400 && ok; it++) {
        int n = rng() % 11 + 1; vector<int> a(n); for (auto& x : a) x = (int)(rng() % 21) - 10;
        if (Solution().maxBalancedSubsequenceSum(a) != brute(a)) { ok = false; cout << "FAIL 2926 brute\n"; }
    }
    vector<int> big(100000); for (int i = 0; i < 100000; i++) big[i] = i * 10000;   // large n, sum needs 64 bits
    if (Solution().maxBalancedSubsequenceSum(big) != 10000LL * 99999 * 100000 / 2) { ok = false; cout << "FAIL 2926 big\n"; }
    if (ok) cout << "OK 2926\n";
}
