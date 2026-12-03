// LC 3347 Maximum Frequency of an Element After Performing Operations II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxFrequency(vector<int>& nums, int k, int numOperations) {
        sort(nums.begin(), nums.end());
        int n = nums.size(), best = 0;
        // case 1: target is an existing value v; equal elements are free, others in [v-k, v+k] cost one op
        for (int i = 0; i < n; ) {
            int j = i; while (j < n && nums[j] == nums[i]) j++;          // nums[i..j-1] == v
            long long v = nums[i];
            int lo = lower_bound(nums.begin(), nums.end(), v - k) - nums.begin();
            int hi = upper_bound(nums.begin(), nums.end(), v + k) - nums.begin();
            best = max(best, min(hi - lo, (j - i) + numOperations));
            i = j;
        }
        // case 2: any target; every element in a window of width 2k needs one op
        for (int l = 0, r = 0; r < n; r++) {
            while ((long long)nums[r] - nums[l] > 2LL * k) l++;
            best = max(best, min(r - l + 1, numOperations));
        }
        return best;
    }
};
// ---- tests ----
int brute(vector<int> a, int k, int ops) {
    int best = 0, mn = *min_element(a.begin(), a.end()), mx = *max_element(a.begin(), a.end());
    for (int t = mn - k; t <= mx + k; t++) {
        int eq = 0, in = 0;
        for (int x : a) { if (x == t) eq++; if (abs(x - t) <= k) in++; }
        best = max(best, eq + min(ops, in - eq));
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{1,4,5}; ok &= Solution().maxFrequency(a, 1, 2) == 2; }
    { vector<int> a{5,11,20,20}; ok &= Solution().maxFrequency(a, 5, 1) == 2; }
    mt19937 rng(59);
    for (int it = 0; it < 600 && ok; it++) {
        int n = 1 + rng() % 9; vector<int> a(n); for (auto& x : a) x = 1 + rng() % 20;
        int k = rng() % 6, ops = rng() % (n + 1);
        vector<int> b = a;
        if (Solution().maxFrequency(b, k, ops) != brute(a, k, ops)) { ok = false; cout << "mismatch\n"; }
    }
    { vector<int> a{1000000000, 1}; ok &= Solution().maxFrequency(a, 1000000000, 2) == 2; }   // overflow guard
    cout << (ok ? "OK 3347" : "FAIL 3347") << "\n";
}
