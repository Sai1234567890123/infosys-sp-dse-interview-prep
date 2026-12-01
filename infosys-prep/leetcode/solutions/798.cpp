// LC 798 Smallest Rotation with Highest Score
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int bestRotation(vector<int>& nums) {
        int n = nums.size();
        // bad[k] = how many elements do NOT score under rotation k (difference array)
        vector<int> diff(n + 1, 0);
        for (int i = 0; i < n; i++) {
            // element at i moves to index (i - k) mod n; it fails when that index < nums[i],
            // which happens for k in the cyclic range [i - nums[i] + 1, i]
            if (nums[i] == 0) continue;                     // 0 always scores
            int lo = ((i - nums[i] + 1) % n + n) % n, hi = i;
            if (lo <= hi) { diff[lo]++; diff[hi + 1]--; }
            else { diff[0]++; diff[hi + 1]--; diff[lo]++; diff[n]--; }   // range wraps around
        }
        int best = 0, bestBad = INT_MAX, bad = 0;
        for (int k = 0; k < n; k++) {
            bad += diff[k];
            if (bad < bestBad) { bestBad = bad; best = k; }   // fewest failures = highest score, smallest k
        }
        return best;
    }
};
// ---- tests ----
int brute(vector<int>& v) {
    int n = v.size(), best = 0, bs = -1;
    for (int k = 0; k < n; k++) { int s = 0; for (int j = 0; j < n; j++) s += v[(j + k) % n] <= j; if (s > bs) { bs = s; best = k; } }
    return best;
}
int main() {
    Solution sol; bool ok = true;
    vector<int> a = {2,3,1,4,0}, b = {1,3,0,2,4};
    ok &= sol.bestRotation(a) == 3;
    ok &= sol.bestRotation(b) == 0;
    mt19937 rng(798);
    for (int t = 0; t < 500 && ok; t++) {
        int n = rng() % 10 + 1; vector<int> v(n); for (int& x : v) x = rng() % n;
        if (sol.bestRotation(v) != brute(v)) ok = false;
    }
    puts(ok ? "OK 798" : "FAIL 798");
}
