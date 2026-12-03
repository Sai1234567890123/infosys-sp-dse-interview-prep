// LC 1330 Reverse Subarray To Maximize Array Value
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxValueAfterReverse(vector<int>& nums) {
        int n = nums.size();
        long long base = 0, gain = 0;
        for (int i = 0; i + 1 < n; i++) base += abs(nums[i] - nums[i + 1]);
        // Reversing nums[L..R] only changes the two boundary differences.
        for (int i = 0; i + 1 < n; i++) {
            // reverse a prefix nums[0..i]: edge (i, i+1) becomes (0, i+1)
            gain = max(gain, (long long)abs(nums[0] - nums[i + 1]) - abs(nums[i] - nums[i + 1]));
            // reverse a suffix nums[i+1..n-1]: edge (i, i+1) becomes (i, n-1)
            gain = max(gain, (long long)abs(nums[n - 1] - nums[i]) - abs(nums[i] - nums[i + 1]));
        }
        // Interior reversal between edges (a,b) and (c,d): gain is at most 2*(min(c,d) - max(a,b)),
        // and that bound is reached, so use the largest pair-minimum and the smallest pair-maximum.
        int maxOfMins = INT_MIN, minOfMaxs = INT_MAX;
        for (int i = 0; i + 1 < n; i++) {
            maxOfMins = max(maxOfMins, min(nums[i], nums[i + 1]));
            minOfMaxs = min(minOfMaxs, max(nums[i], nums[i + 1]));
        }
        gain = max(gain, 2LL * (maxOfMins - minOfMaxs));
        return (int)(base + gain);
    }
};
// ---- tests ----
int brute(vector<int> a) {
    int n = a.size(), best = INT_MIN;
    for (int l = 0; l < n; l++) for (int r = l; r < n; r++) {
        vector<int> b = a; reverse(b.begin() + l, b.begin() + r + 1);
        int v = 0; for (int i = 0; i + 1 < n; i++) v += abs(b[i] - b[i + 1]);
        best = max(best, v);
    }
    return best;
}
int main() {
    bool ok = true;
    auto chk = [&](vector<int> a, int exp) { int r = Solution().maxValueAfterReverse(a); if (r != exp) { ok = false; cout << "got " << r << " exp " << exp << "\n"; } };
    chk({2,3,1,5,4}, 10);
    chk({2,4,9,24,2,1,10}, 68);
    mt19937 rng(131);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 2 + rng() % 9; vector<int> a(n); for (auto &x : a) x = (int)(rng() % 21) - 10;
        chk(a, brute(a));
    }
    cout << (ok ? "OK 1330" : "FAIL 1330") << "\n";
}
