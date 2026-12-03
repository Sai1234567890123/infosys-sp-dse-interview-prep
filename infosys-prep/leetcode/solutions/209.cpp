// LC 209 Minimum Size Subarray Sum
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minSubArrayLen(int target, vector<int>& nums) {
        int n = nums.size(), l = 0, best = INT_MAX;
        long long sum = 0;
        for (int r = 0; r < n; r++) {
            sum += nums[r];                  // extend window to the right
            while (sum >= target) {          // window is good: record it and try to shrink
                best = min(best, r - l + 1);
                sum -= nums[l++];
            }
        }
        return best == INT_MAX ? 0 : best;
    }
};
// ---- tests ----
int brute(int t, const vector<int>& a) {
    int n = a.size(), best = 0;
    for (int i = 0; i < n; i++) {
        long long s = 0;
        for (int j = i; j < n; j++) { s += a[j]; if (s >= t) { if (!best || j - i + 1 < best) best = j - i + 1; break; } }
    }
    return best;
}
int main() {
    bool ok = true;
    auto chk = [&](int t, vector<int> a, int exp) {
        int got = Solution().minSubArrayLen(t, a);
        if (got != exp) { ok = false; cout << "FAIL 209 got " << got << " exp " << exp << "\n"; }
    };
    chk(7, {2,3,1,2,4,3}, 2); chk(4, {1,4,4}, 1); chk(11, {1,1,1,1,1,1,1,1}, 0);
    mt19937 rng(17);
    for (int it = 0; it < 500; it++) {
        int n = 1 + rng() % 10; vector<int> a(n);
        for (auto &x : a) x = 1 + rng() % 6;
        int t = 1 + rng() % 30;
        chk(t, a, brute(t, a));
    }
    cout << (ok ? "OK 209" : "FAIL 209") << "\n";
}
