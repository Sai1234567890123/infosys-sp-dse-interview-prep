// LC 2968 Apply Operations to Maximize Frequency Score
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxFrequencyScore(vector<int>& nums, long long k) {
        sort(nums.begin(), nums.end());
        int n = nums.size();
        vector<long long> pre(n + 1, 0);
        for (int i = 0; i < n; i++) pre[i + 1] = pre[i] + nums[i];
        // cost to make sorted nums[l..r] all equal: move everything to the median
        auto cost = [&](int l, int r) {
            int m = (l + r) / 2;
            long long left = (long long)nums[m] * (m - l) - (pre[m] - pre[l]);
            long long right = (pre[r + 1] - pre[m + 1]) - (long long)nums[m] * (r - m);
            return left + right;
        };
        int best = 0;
        for (int l = 0, r = 0; r < n; r++) {         // the best window for each right end, sliding
            while (cost(l, r) > k) l++;
            best = max(best, r - l + 1);
        }
        return best;
    }
};
// ---- tests ----
int brute(vector<int> a, long long k) {             // for each target value, take the cheapest elements first
    int best = 0;
    for (int t : a) {
        vector<long long> c; for (int x : a) c.push_back(llabs((long long)x - t));
        sort(c.begin(), c.end()); long long s = 0; int cnt = 0;
        for (long long x : c) { if (s + x > k) break; s += x; cnt++; }
        best = max(best, cnt);
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{1,2,6,4}; ok &= Solution().maxFrequencyScore(a, 3) == 3; }
    { vector<int> a{1,4,4,2,4}; ok &= Solution().maxFrequencyScore(a, 0) == 3; }
    if (!ok) { cout << "FAIL 2968 examples\n"; return 0; }
    mt19937 rng(157);
    for (int it = 0; it < 500; it++) {
        int n = 1 + rng() % 12; vector<int> a(n); for (auto& x : a) x = 1 + rng() % 30; long long k = rng() % 40;
        auto b = a;
        if (Solution().maxFrequencyScore(a, k) != brute(b, k)) { cout << "FAIL 2968 brute\n"; return 0; }
    }
    { vector<int> a(100000); for (int i = 0; i < 100000; i++) a[i] = 1 + rng() % 1000000000;   // big values: cost to median < 5e13 <= k
      ok &= Solution().maxFrequencyScore(a, 100000000000000LL) == 100000; }
    cout << (ok ? "OK 2968\n" : "FAIL 2968 big\n");
}
