// LC 452 Minimum Number of Arrows to Burst Balloons
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int findMinArrowShots(vector<vector<int>>& points) {
        // sort by end; shoot at the end of the first unburst balloon
        sort(points.begin(), points.end(), [](const vector<int>& a, const vector<int>& b) { return a[1] < b[1]; });
        int arrows = 1;
        long long pos = points[0][1];
        for (auto &p : points) {
            if (p[0] > pos) {          // not hit by the last arrow
                arrows++;
                pos = p[1];
            }
        }
        return arrows;
    }
};
// ---- tests ----
int brute(vector<vector<int>> p) {
    // try every subset of candidate positions (balloon ends are enough)
    int n = p.size(), best = n;
    for (int m = 1; m < (1 << n); m++) {
        int c = __builtin_popcount(m); if (c >= best) continue;
        bool all = true;
        for (auto &b : p) { bool hit = false; for (int j = 0; j < n; j++) if (m >> j & 1 && b[0] <= p[j][1] && p[j][1] <= b[1]) hit = true; if (!hit) { all = false; break; } }
        if (all) best = c;
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<vector<int>> a{{10,16},{2,8},{1,6},{7,12}}; ok &= Solution().findMinArrowShots(a) == 2; }
    { vector<vector<int>> a{{1,2},{3,4},{5,6},{7,8}}; ok &= Solution().findMinArrowShots(a) == 4; }
    { vector<vector<int>> a{{1,2},{2,3},{3,4},{4,5}}; ok &= Solution().findMinArrowShots(a) == 2; }
    { vector<vector<int>> a{{INT_MIN,INT_MAX},{INT_MIN,0}}; ok &= Solution().findMinArrowShots(a) == 1; }
    mt19937 rng(452);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 8; vector<vector<int>> a(n);
        for (auto &b : a) { int s = (int)(rng() % 20) - 10; b = {s, s + 1 + (int)(rng() % 6)}; }
        int exp = brute(a); if (Solution().findMinArrowShots(a) != exp) ok = false;
    }
    cout << (ok ? "OK 452" : "FAIL 452") << "\n";
}
