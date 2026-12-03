// LC 1818 Minimum Absolute Sum Difference
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minAbsoluteSumDiff(vector<int>& nums1, vector<int>& nums2) {
        const int MOD = 1e9 + 7;
        vector<int> sorted1(nums1);
        sort(sorted1.begin(), sorted1.end());
        long long total = 0;
        int bestGain = 0;                          // largest reduction from one replacement
        for (int i = 0; i < (int)nums1.size(); i++) {
            int cur = abs(nums1[i] - nums2[i]);
            total += cur;
            // closest nums1 value to nums2[i]: the neighbours of its lower_bound position
            auto it = lower_bound(sorted1.begin(), sorted1.end(), nums2[i]);
            int closest = INT_MAX;
            if (it != sorted1.end()) closest = min(closest, *it - nums2[i]);
            if (it != sorted1.begin()) closest = min(closest, nums2[i] - *prev(it));
            bestGain = max(bestGain, cur - closest);
        }
        return (int)((total - bestGain) % MOD);    // subtract before taking the modulo
    }
};
// ---- tests ----
int brute(vector<int>& a, vector<int>& b) {
    int n = a.size(); long long best = LLONG_MAX;
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) {
        long long s = 0; for (int k = 0; k < n; k++) s += abs((k == i ? a[j] : a[k]) - b[k]); best = min(best, s);
    }
    return (int)(best % 1000000007);
}
int main() {
    bool ok = true;
    { vector<int> a{1,7,5}, b{2,3,5}; ok &= Solution().minAbsoluteSumDiff(a, b) == 3; }
    { vector<int> a{2,4,6,8,10}, b{2,4,6,8,10}; ok &= Solution().minAbsoluteSumDiff(a, b) == 0; }
    { vector<int> a{1,10,4,4,2,7}, b{9,3,5,1,7,4}; ok &= Solution().minAbsoluteSumDiff(a, b) == 20; }
    mt19937 rng(149);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 8; vector<int> a(n), b(n); for (auto& x : a) x = 1 + rng() % 20;
        for (auto& x : b) x = 1 + rng() % 20;
        if (Solution().minAbsoluteSumDiff(a, b) != brute(a, b)) ok = false;
    }
    cout << (ok ? "OK 1818" : "FAIL 1818") << "\n";
}
