// LC 3098 Find the Sum of Subsequence Powers
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int sumOfPowers(vector<int>& nums, int k) {
        const long long MOD = 1e9 + 7;
        int n = nums.size();
        sort(nums.begin(), nums.end());
        // candidate powers: all distinct positive pairwise differences
        vector<long long> diffs;
        for (int i = 0; i < n; i++)
            for (int j = i + 1; j < n; j++)
                if (nums[j] > nums[i]) diffs.push_back((long long)nums[j] - nums[i]);
        sort(diffs.begin(), diffs.end());
        diffs.erase(unique(diffs.begin(), diffs.end()), diffs.end());

        // count(g) = number of k-subsequences whose adjacent (sorted) gaps are all >= g
        auto countAtLeast = [&](long long g) -> long long {
            // f[len][i] = subsequences of length len ending at i; pre = prefix sums over i
            vector<vector<long long>> pre(k + 1, vector<long long>(n + 1, 0));
            vector<int> lim(n);                                   // valid previous indices are [0, lim[i])
            for (int i = 0, p = 0; i < n; i++) {
                while (p < i && (long long)nums[i] - nums[p] >= g) p++;
                lim[i] = p;
            }
            long long total = 0;
            for (int len = 1; len <= k; len++)
                for (int i = 0; i < n; i++) {
                    long long f = (len == 1) ? 1 : pre[len - 1][lim[i]];
                    pre[len][i + 1] = (pre[len][i] + f) % MOD;
                    if (len == k) total = (total + f) % MOD;
                }
            return total;
        };
        // power = sum over candidates d_i <= power of (d_i - d_{i-1}), so
        // answer = sum_i (d_i - d_{i-1}) * count(power >= d_i)
        long long ans = 0, prev = 0;
        for (long long d : diffs) {
            ans = (ans + (d - prev) % MOD * countAtLeast(d)) % MOD;
            prev = d;
        }
        return (int)ans;
    }
};
// ---- tests ----
long long brute(vector<int> a, int k) {
    int n = a.size(); long long s = 0;
    for (int mask = 0; mask < (1 << n); mask++) {
        if (__builtin_popcount(mask) != k) continue;
        long long mn = LLONG_MAX;
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++)
            if ((mask >> i & 1) && (mask >> j & 1)) mn = min(mn, llabs((long long)a[i] - a[j]));
        s += mn;
    }
    return s % 1000000007LL;
}
int main() {
    bool ok = true;
    vector<tuple<vector<int>, int, int>> tests = {{{1,2,3,4}, 3, 4}, {{2,2}, 2, 0}, {{4,3,-1}, 2, 10}};
    for (auto& [a, k, exp] : tests) {
        int got = Solution().sumOfPowers(a, k);
        if (got != exp) { ok = false; cout << "FAIL 3098 got " << got << " exp " << exp << "\n"; }
    }
    mt19937 rng(3098);
    for (int t = 0; t < 400 && ok; t++) {
        int n = rng() % 11 + 2, k = rng() % (n - 1) + 2;
        vector<int> a(n); for (auto& x : a) x = (t % 3 == 0) ? (int)(rng() % 200000001) - 100000000 : (int)(rng() % 15) - 5;
        int g = Solution().sumOfPowers(a, k); long long b = brute(a, k);
        if (g != b) { ok = false; cout << "FAIL 3098 random got " << g << " exp " << b << "\n"; }
    }
    if (ok) cout << "OK 3098\n";
}
