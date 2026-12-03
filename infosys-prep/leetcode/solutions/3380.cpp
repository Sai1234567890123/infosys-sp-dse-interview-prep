// LC 3380 Maximum Area Rectangle With Point Constraints I
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxRectangleArea(vector<vector<int>>& points) {
        set<pair<int,int>> has;
        for (auto& p : points) has.insert({p[0], p[1]});
        int n = points.size(), best = -1;
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) {
            // treat points[i] as bottom-left and points[j] as top-right corner
            int x1 = points[i][0], y1 = points[i][1], x2 = points[j][0], y2 = points[j][1];
            if (x1 >= x2 || y1 >= y2) continue;
            if (!has.count({x1, y2}) || !has.count({x2, y1})) continue;   // other two corners must exist
            int inside = 0;   // points on the border or inside (must be exactly the 4 corners)
            for (auto& p : points)
                if (p[0] >= x1 && p[0] <= x2 && p[1] >= y1 && p[1] <= y2) inside++;
            if (inside == 4) best = max(best, (x2 - x1) * (y2 - y1));
        }
        return best;
    }
};
// ---- tests ----
int brute(const vector<vector<int>>& pts) {
    // enumerate every 4-subset, check it forms an axis-parallel rectangle with nothing else in it
    int n = pts.size(), best = -1;
    for (int a = 0; a < n; a++) for (int b = a + 1; b < n; b++) for (int c = b + 1; c < n; c++) for (int d = c + 1; d < n; d++) {
        vector<int> id{a, b, c, d}; set<int> xs, ys; set<pair<int,int>> s;
        for (int t : id) { xs.insert(pts[t][0]); ys.insert(pts[t][1]); s.insert({pts[t][0], pts[t][1]}); }
        if (xs.size() != 2 || ys.size() != 2) continue;
        int x1 = *xs.begin(), x2 = *xs.rbegin(), y1 = *ys.begin(), y2 = *ys.rbegin();
        if (!s.count({x1,y1}) || !s.count({x1,y2}) || !s.count({x2,y1}) || !s.count({x2,y2})) continue;
        bool good = true;
        for (int t = 0; t < n; t++) if (t != a && t != b && t != c && t != d)
            if (pts[t][0] >= x1 && pts[t][0] <= x2 && pts[t][1] >= y1 && pts[t][1] <= y2) good = false;
        if (good) best = max(best, (x2 - x1) * (y2 - y1));
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<vector<int>> p{{1,1},{1,3},{3,1},{3,3}}; ok &= Solution().maxRectangleArea(p) == 4; }
    { vector<vector<int>> p{{1,1},{1,3},{3,1},{3,3},{2,2}}; ok &= Solution().maxRectangleArea(p) == -1; }
    { vector<vector<int>> p{{1,1},{1,3},{3,1},{3,3},{1,2},{3,2}}; ok &= Solution().maxRectangleArea(p) == 2; }
    if (!ok) { cout << "FAIL 3380 examples\n"; return 0; }
    mt19937 rng(23);
    for (int it = 0; it < 500; it++) {
        int n = 1 + rng() % 10; set<pair<int,int>> s;
        while ((int)s.size() < n) s.insert({(int)(rng() % 4), (int)(rng() % 4)});
        vector<vector<int>> p; for (auto& q : s) p.push_back({q.first, q.second});
        shuffle(p.begin(), p.end(), rng);
        if (Solution().maxRectangleArea(p) != brute(p)) { ok = false; break; }
    }
    cout << (ok ? "OK 3380" : "FAIL 3380 brute") << "\n";
}
