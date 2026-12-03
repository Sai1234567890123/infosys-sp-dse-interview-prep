// LC 149 Max Points on a Line
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxPoints(vector<vector<int>>& points) {
        int n = points.size(), best = 1;
        for (int i = 0; i < n; i++) {
            // every line through point i is identified by its reduced direction (dx, dy)
            map<pair<int,int>, int> cnt;
            for (int j = i + 1; j < n; j++) {
                int dx = points[j][0] - points[i][0], dy = points[j][1] - points[i][1];
                int g = __gcd(abs(dx), abs(dy));            // points are distinct, so g > 0
                dx /= g; dy /= g;
                if (dx < 0 || (dx == 0 && dy < 0)) { dx = -dx; dy = -dy; }   // one sign for both directions
                best = max(best, ++cnt[{dx, dy}] + 1);      // +1 for point i itself
            }
        }
        return best;
    }
};
// ---- tests ----
int brute(vector<vector<int>>& p) {   // every pair defines a line; count points with zero cross product
    int n = p.size(), best = min(n, 2); if (n == 1) return 1;
    for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) {
        int c = 0;
        for (int k = 0; k < n; k++) { long long cr = (long long)(p[j][0] - p[i][0]) * (p[k][1] - p[i][1]) - (long long)(p[j][1] - p[i][1]) * (p[k][0] - p[i][0]); c += cr == 0; }
        best = max(best, c);
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<vector<int>> p{{1,1},{2,2},{3,3}}; ok &= Solution().maxPoints(p) == 3; }
    { vector<vector<int>> p{{1,1},{3,2},{5,3},{4,1},{2,3},{1,4}}; ok &= Solution().maxPoints(p) == 4; }
    { vector<vector<int>> p{{0,0}}; ok &= Solution().maxPoints(p) == 1; }
    mt19937 rng(167);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 15, R = 3 + rng() % 5; set<pair<int,int>> s;
        while ((int)s.size() < n && (int)s.size() < R * R) s.insert({(int)(rng() % R) - R / 2, (int)(rng() % R) - R / 2});
        vector<vector<int>> p; for (auto& q : s) p.push_back({q.first, q.second});
        if (Solution().maxPoints(p) != brute(p)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 149" : "FAIL 149") << "\n";
}
