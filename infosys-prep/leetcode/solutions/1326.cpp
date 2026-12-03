// LC 1326 Minimum Number of Taps to Open to Water a Garden
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minTaps(int n, vector<int>& ranges) {
        // reach[l] = furthest right end of any tap whose interval starts at l (clamped to [0, n])
        vector<int> reach(n + 1, 0);
        for (int i = 0; i <= n; i++) {
            int l = max(0, i - ranges[i]), r = min(n, i + ranges[i]);
            reach[l] = max(reach[l], r);
        }
        // now it is "Jump Game II": from covered point x we can extend to reach[y] for any y <= x
        int taps = 0, end = 0, far = 0;      // end = right edge covered by the taps chosen so far
        for (int i = 0; i < n; i++) {
            far = max(far, reach[i]);        // best extension among intervals starting at <= i
            if (i == end) {                  // must open another tap to go past i
                if (far <= i) return -1;     // nothing covers (i, i+1)
                taps++;
                end = far;
            }
        }
        return taps;
    }
};
// ---- tests ----
int brute(int n, vector<int>& r) {          // try every set of taps
    int best = INT_MAX;
    for (int m = 0; m < (1 << (n + 1)); m++) {
        bool all = true;
        for (int x = 0; x < n && all; x++) {   // unit segment [x, x+1] must lie inside one open tap
            bool cov = false;
            for (int i = 0; i <= n; i++) if ((m >> i & 1) && i - r[i] <= x && x + 1 <= i + r[i]) cov = true;
            all = cov;
        }
        if (all) best = min(best, __builtin_popcount(m));
    }
    return best == INT_MAX ? -1 : best;
}
int main() {
    bool ok = true;
    { vector<int> r{3,4,1,1,0,0}; ok &= Solution().minTaps(5, r) == 1; }
    { vector<int> r{0,0,0,0}; ok &= Solution().minTaps(3, r) == -1; }
    mt19937 rng(139);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 10; vector<int> r(n + 1); for (auto& x : r) x = rng() % 4;
        if (Solution().minTaps(n, r) != brute(n, r)) { ok = false; cout << "FAIL 1326 case\n"; }
    }
    cout << (ok ? "OK 1326" : "FAIL 1326") << "\n";
}
