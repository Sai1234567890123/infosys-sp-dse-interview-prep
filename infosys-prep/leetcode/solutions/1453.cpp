// LC 1453 Maximum Number of Darts Inside of a Circular Dartboard
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int numPoints(vector<vector<int>>& darts, int r) {
        int n = darts.size(), ans = 1;                       // a single dart always fits
        const double EPS = 1e-7;
        auto countIn = [&](double cx, double cy) {
            int c = 0;
            for (auto &d : darts) {
                double dx = d[0] - cx, dy = d[1] - cy;
                if (dx * dx + dy * dy <= (double)r * r + EPS) c++;
            }
            return c;
        };
        for (int i = 0; i < n; i++)
            for (int j = i + 1; j < n; j++) {
                double x1 = darts[i][0], y1 = darts[i][1], x2 = darts[j][0], y2 = darts[j][1];
                double dx = x2 - x1, dy = y2 - y1, d2 = dx * dx + dy * dy;
                if (d2 > 4.0 * r * r) continue;              // too far apart to be on one circle of radius r
                double d = sqrt(d2), mx = (x1 + x2) / 2, my = (y1 + y2) / 2;
                double h = sqrt(max(0.0, (double)r * r - d2 / 4));   // distance from midpoint to centre
                double ux = -dy / d, uy = dx / d;             // unit vector perpendicular to AB
                ans = max(ans, countIn(mx + h * ux, my + h * uy));   // both circles through A and B
                ans = max(ans, countIn(mx - h * ux, my - h * uy));
            }
        return ans;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<vector<int>> d{{-2,0},{2,0},{0,2},{0,-2}}; if (Solution().numPoints(d, 2) != 4) ok = false; }
    { vector<vector<int>> d{{-3,0},{3,0},{2,6},{5,4},{0,9},{7,8}}; if (Solution().numPoints(d, 5) != 5) ok = false; }
    { vector<vector<int>> d{{0,0}}; if (Solution().numPoints(d, 1) != 1) ok = false; }
    { vector<vector<int>> d{{0,0},{10,0}}; if (Solution().numPoints(d, 1) != 1) ok = false; }
    // sanity: the answer is never below the count for random centres
    mt19937 rng(17);
    for (int it = 0; it < 200 && ok; it++) {
        int n = 1 + rng() % 8, r = 1 + rng() % 4;
        set<pair<int,int>> s; while ((int)s.size() < n) s.insert({(int)(rng() % 11) - 5, (int)(rng() % 11) - 5});
        vector<vector<int>> d; for (auto [x, y] : s) d.push_back({x, y});
        int ans = Solution().numPoints(d, r);
        for (int t = 0; t < 2000; t++) {
            double cx = (rng() % 2001) / 100.0 - 10, cy = (rng() % 2001) / 100.0 - 10; int c = 0;
            for (auto &p : d) if ((p[0] - cx) * (p[0] - cx) + (p[1] - cy) * (p[1] - cy) <= r * r) c++;
            if (c > ans) { ok = false; cout << "random centre beats answer\n"; break; }
        }
    }
    cout << (ok ? "OK 1453" : "FAIL 1453") << "\n";
}
