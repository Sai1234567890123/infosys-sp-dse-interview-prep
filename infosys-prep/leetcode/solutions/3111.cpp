// LC 3111 Minimum Rectangles to Cover Points
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minRectanglesToCoverPoints(vector<vector<int>>& points, int w) {
        // height is free (a rectangle can be as tall as needed), so only x matters
        vector<int> xs;
        for (auto& p : points) xs.push_back(p[0]);
        sort(xs.begin(), xs.end());
        int cnt = 0;
        long long coverEnd = -1;                     // right edge of the last rectangle
        for (int x : xs) {
            if (x > coverEnd) {                      // not covered: start a rectangle at x
                cnt++;
                coverEnd = (long long)x + w;
            }
        }
        return cnt;
    }
};
// ---- tests ----
int brute(vector<vector<int>> p, int w) {
    vector<int> xs; for (auto& q : p) xs.push_back(q[0]);
    sort(xs.begin(), xs.end()); xs.erase(unique(xs.begin(), xs.end()), xs.end());
    int m = xs.size(), best = INT_MAX;
    for (int mask = 1; mask < (1 << m); mask++) {   // rectangles starting at chosen x values
        bool ok = true;
        for (int x : xs) { bool c = false; for (int i = 0; i < m; i++) if (mask >> i & 1 && xs[i] <= x && x <= xs[i] + w) c = true; if (!c) ok = false; }
        if (ok) best = min(best, __builtin_popcount(mask));
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<vector<int>> p{{2,1},{1,0},{1,4},{1,8},{3,5},{4,6}}; ok &= Solution().minRectanglesToCoverPoints(p, 1) == 2; }
    { vector<vector<int>> p{{0,0},{1,1},{2,2},{3,3},{4,4},{5,5},{6,6}}; ok &= Solution().minRectanglesToCoverPoints(p, 2) == 3; }
    { vector<vector<int>> p{{2,3},{1,2}}; ok &= Solution().minRectanglesToCoverPoints(p, 0) == 2; }
    mt19937 rng(71);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 9; vector<vector<int>> p; set<pair<int,int>> s;
        while ((int)s.size() < n) s.insert({(int)(rng() % 12), (int)(rng() % 5)});
        for (auto& q : s) p.push_back({q.first, q.second});
        int w = rng() % 4;
        if (Solution().minRectanglesToCoverPoints(p, w) != brute(p, w)) ok = false;
    }
    cout << (ok ? "OK 3111" : "FAIL 3111") << "\n";
}
