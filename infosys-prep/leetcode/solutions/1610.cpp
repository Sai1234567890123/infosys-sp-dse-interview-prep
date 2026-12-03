// LC 1610 Maximum Number of Visible Points
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int visiblePoints(vector<vector<int>>& points, int angle, vector<int>& location) {
        int same = 0;                               // points at our own position are always visible
        vector<double> ang;
        for (auto& p : points) {
            int dx = p[0] - location[0], dy = p[1] - location[1];
            if (dx == 0 && dy == 0) { same++; continue; }
            ang.push_back(atan2(dy, dx) * 180.0 / M_PI);   // polar angle in degrees, (-180, 180]
        }
        sort(ang.begin(), ang.end());
        int m = ang.size();
        for (int i = 0; i < m; i++) ang.push_back(ang[i] + 360.0);   // unroll the circle for wrap-around
        int best = 0, l = 0;
        const double eps = 1e-9;
        for (int r = 0; r < (int)ang.size(); r++) {  // window [l, r] must span at most `angle` degrees
            while (ang[r] - ang[l] > angle + eps) l++;
            best = max(best, min(r - l + 1, m));     // never count a point twice
        }
        return best + same;
    }
};
// ---- tests ----
int brute(const vector<vector<int>>& pts, int angle, const vector<int>& loc) {
    int same = 0; vector<double> a;
    for (auto &p : pts) { int dx = p[0] - loc[0], dy = p[1] - loc[1]; if (!dx && !dy) same++; else a.push_back(atan2(dy, dx) * 180.0 / M_PI); }
    int best = 0;
    for (double s : a) { int c = 0; for (double t : a) { double d = fmod(t - s + 720.0, 360.0); if (d > 360.0 - 1e-9) d = 0; if (d <= angle + 1e-9) c++; } best = max(best, c); }
    return best + same;
}
int main() {
    bool ok = true;
    { vector<vector<int>> p{{2,1},{2,2},{3,3}}; vector<int> l{1,1}; ok &= Solution().visiblePoints(p, 90, l) == 3; }
    { vector<vector<int>> p{{2,1},{2,2},{3,4},{1,1}}; vector<int> l{1,1}; ok &= Solution().visiblePoints(p, 90, l) == 4; }
    { vector<vector<int>> p{{1,0},{2,1}}; vector<int> l{1,1}; ok &= Solution().visiblePoints(p, 13, l) == 1; }
    mt19937 rng(79);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 10; vector<vector<int>> p(n); for (auto &q : p) q = {(int)(rng() % 7), (int)(rng() % 7)};
        vector<int> l{(int)(rng() % 7), (int)(rng() % 7)}; int ang = (rng() % 3 == 0) ? (int)(rng() % 4) * 45 : (int)(rng() % 360);
        if (Solution().visiblePoints(p, ang, l) != brute(p, ang, l)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 1610" : "FAIL 1610") << "\n";
}
