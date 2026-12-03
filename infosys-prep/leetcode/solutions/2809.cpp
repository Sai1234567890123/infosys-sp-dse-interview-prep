// LC 2809 Minimum Time to Make Array Sum At Most x
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumTime(vector<int>& nums1, vector<int>& nums2, int x) {
        int n = nums1.size();
        vector<int> idx(n);
        iota(idx.begin(), idx.end(), 0);
        // indices reset later should have the larger growth rate nums2 -> process by nums2 ascending
        sort(idx.begin(), idx.end(), [&](int a, int b) { return nums2[a] < nums2[b]; });
        // dp[j] = max total removed when j indices are reset, the j-th one at second j
        vector<long long> dp(n + 1, LLONG_MIN / 2);
        dp[0] = 0;
        for (int t = 0; t < n; t++) {
            int i = idx[t];
            for (int j = t + 1; j >= 1; j--)             // 0/1 knapsack, j goes down
                dp[j] = max(dp[j], dp[j - 1] + nums1[i] + (long long)nums2[i] * j);
        }
        long long s1 = accumulate(nums1.begin(), nums1.end(), 0LL);
        long long s2 = accumulate(nums2.begin(), nums2.end(), 0LL);
        for (int t = 0; t <= n; t++)                     // more than n seconds never helps
            if (s1 + s2 * t - dp[t] <= x) return t;
        return -1;
    }
};
// ---- tests ----
int brute(vector<int> a, vector<int> b, int x) {       // try every sequence of resets for t seconds
    int n = a.size();
    for (int t = 0; t <= n + 2; t++) {
        long long total = 1; for (int i = 0; i < t; i++) total *= n;
        for (long long code = 0; code < total; code++) {
            vector<long long> v(a.begin(), a.end()); long long c = code;
            for (int s = 0; s < t; s++) { for (int i = 0; i < n; i++) v[i] += b[i]; v[c % n] = 0; c /= n; }
            if (accumulate(v.begin(), v.end(), 0LL) <= x) return t;
        }
    }
    return -1;
}
int main() {
    bool ok = true;
    { vector<int> a{1,2,3}, b{1,2,3}; ok &= Solution().minimumTime(a, b, 4) == 3; }
    { vector<int> a{1,2,3}, b{3,3,3}; ok &= Solution().minimumTime(a, b, 4) == -1; }
    mt19937 rng(41);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 4; vector<int> a(n), b(n);
        for (auto& v : a) v = 1 + rng() % 8;
        for (auto& v : b) v = rng() % 5;
        int x = rng() % 25;
        if (Solution().minimumTime(a, b, x) != brute(a, b, x)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 2809" : "FAIL 2809") << "\n";
}
