// LC 3473 Sum of K Subarrays With Length at Least M
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxSum(vector<int>& nums, int k, int m) {
        int n = nums.size();
        const long long NEG = LLONG_MIN / 4;
        vector<long long> pre(n + 1, 0);
        for (int i = 0; i < n; i++) pre[i + 1] = pre[i] + nums[i];
        // prev[i] = best sum of (j-1) subarrays inside the first i elements
        vector<long long> prev(n + 1, 0), cur(n + 1);
        for (int j = 1; j <= k; j++) {
            fill(cur.begin(), cur.end(), NEG);
            long long bestStart = NEG;   // max over t <= i-m of prev[t] - pre[t]
            for (int i = 1; i <= n; i++) {
                cur[i] = cur[i - 1];     // element i-1 not used by the j-th subarray
                if (i >= m) {
                    int t = i - m;       // the j-th subarray may start at any t <= i-m
                    if (prev[t] > NEG) bestStart = max(bestStart, prev[t] - pre[t]);
                    if (bestStart > NEG) cur[i] = max(cur[i], bestStart + pre[i]);   // it ends at i-1
                }
            }
            swap(prev, cur);
        }
        return (int)prev[n];
    }
};
// ---- tests ----
long long rec(const vector<int>& a, int pos, int k, int m) {
    if (k == 0) return 0;
    int n = a.size(); long long best = LLONG_MIN / 4;
    if (pos >= n) return best;
    best = max(best, rec(a, pos + 1, k, m));                     // skip a[pos]
    long long s = 0;
    for (int e = pos; e < n; e++) { s += a[e]; if (e - pos + 1 >= m) { long long r = rec(a, e + 1, k - 1, m); if (r > LLONG_MIN / 4) best = max(best, s + r); } }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{1,2,-1,3,3,4}; ok &= Solution().maxSum(a, 2, 2) == 13; }
    { vector<int> a{-10,3,-1,-2}; ok &= Solution().maxSum(a, 4, 1) == -10; }
    if (!ok) { cout << "FAIL 3473 examples\n"; return 0; }
    mt19937 rng(101);
    for (int it = 0; it < 400; it++) {
        int n = 1 + rng() % 9, m = 1 + rng() % 3; if (n < m) continue;
        int k = 1 + rng() % (n / m); vector<int> a(n); for (auto& x : a) x = (int)(rng() % 21) - 10;
        if (Solution().maxSum(a, k, m) != rec(a, 0, k, m)) { ok = false; break; }
    }
    cout << (ok ? "OK 3473" : "FAIL 3473 brute") << "\n";
}
