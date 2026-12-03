// LC 963 Minimum Area Rectangle II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    double minAreaFreeRect(vector<vector<int>>& points) {
        int n = points.size();
        // a rectangle's two diagonals share the same midpoint and the same length;
        // group point pairs by (2*midpoint, squared length)
        map<tuple<int, int, long long>, vector<pair<int, int>>> groups;
        for (int i = 0; i < n; i++)
            for (int j = i + 1; j < n; j++) {
                long long dx = points[i][0] - points[j][0], dy = points[i][1] - points[j][1];
                groups[{points[i][0] + points[j][0], points[i][1] + points[j][1], dx * dx + dy * dy}].push_back({i, j});
            }
        double best = 0;
        for (auto& [key, v] : groups)
            for (size_t a = 0; a < v.size(); a++)
                for (size_t b = a + 1; b < v.size(); b++) {
                    // corners p, q (from pair a) and r (from pair b): sides are p-r and q-r
                    auto& p = points[v[a].first]; auto& q = points[v[a].second]; auto& r = points[v[b].first];
                    double s1 = hypot(p[0] - r[0], p[1] - r[1]), s2 = hypot(q[0] - r[0], q[1] - r[1]);
                    double area = s1 * s2;
                    if (best == 0 || area < best) best = area;
                }
        return best;
    }
};
// ---- tests ----
double brute(vector<vector<int>>& P) {
    int n = P.size(); double best = 0;
    set<pair<int, int>> S; for (auto& p : P) S.insert({p[0], p[1]});
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) for (int k = 0; k < n; k++) {
        if (i == j || j == k || i == k) continue;
        // right angle at j between i and k, 4th point = i + k - j
        long long ax = P[i][0] - P[j][0], ay = P[i][1] - P[j][1], bx = P[k][0] - P[j][0], by = P[k][1] - P[j][1];
        if (ax * bx + ay * by != 0) continue;
        if (!S.count({P[i][0] + P[k][0] - P[j][0], P[i][1] + P[k][1] - P[j][1]})) continue;
        double a = hypot(ax, ay) * hypot(bx, by);
        if (best == 0 || a < best) best = a;
    }
    return best;
}
int main() {
    bool ok = true;
    auto chk = [&](vector<vector<int>> p, double e, int id) {
        if (fabs(Solution().minAreaFreeRect(p) - e) > 1e-5) { ok = false; cout << "FAIL 963 ex" << id << "\n"; }
    };
    chk({{1,2},{2,1},{1,0},{0,1}}, 2, 1);
    chk({{0,1},{2,1},{1,1},{1,0},{2,0}}, 1, 2);
    chk({{0,3},{1,2},{3,1},{1,3},{2,1}}, 0, 3);
    mt19937 rng(9);
    for (int t = 0; t < 300 && ok; t++) {
        set<pair<int, int>> S; int n = rng() % 12 + 1;
        while ((int)S.size() < n) S.insert({(int)(rng() % 5), (int)(rng() % 5)});
        vector<vector<int>> p; for (auto& [x, y] : S) p.push_back({x, y});
        if (fabs(brute(p) - Solution().minAreaFreeRect(p)) > 1e-5) { ok = false; cout << "FAIL 963 brute\n"; }
    }
    if (ok) cout << "OK 963\n";
}
