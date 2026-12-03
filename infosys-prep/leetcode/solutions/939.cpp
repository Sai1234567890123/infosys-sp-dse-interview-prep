// LC 939 Minimum Area Rectangle
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minAreaRect(vector<vector<int>>& points) {
        set<pair<int,int>> st;
        for (auto& p : points) st.insert({p[0], p[1]});
        int n = points.size(), best = INT_MAX;
        for (int i = 0; i < n; i++)
            for (int j = i + 1; j < n; j++) {
                int x1 = points[i][0], y1 = points[i][1], x2 = points[j][0], y2 = points[j][1];
                if (x1 == x2 || y1 == y2) continue;    // need a proper diagonal
                // the other two corners must exist
                if (st.count({x1, y2}) && st.count({x2, y1}))
                    best = min(best, abs(x1 - x2) * abs(y1 - y2));
            }
        return best == INT_MAX ? 0 : best;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](vector<vector<int>> p, int e) { if (Solution().minAreaRect(p) != e) ok = false, cout << "FAIL 939 ex\n"; };
    chk({{1,1},{1,3},{3,1},{3,3},{2,2}}, 4); chk({{1,1},{1,3},{3,1},{3,3},{4,1},{4,3}}, 2);
    mt19937 rng(10);
    for (int t = 0; t < 300; t++) {
        set<pair<int,int>> s; int k = rng()%12+1; while ((int)s.size() < k) s.insert({(int)(rng()%5), (int)(rng()%5)});
        vector<vector<int>> p; for (auto& q : s) p.push_back({q.first, q.second});
        int best = 0;
        for (int a = 0; a < 5; a++) for (int b = a+1; b < 5; b++) for (int c = 0; c < 5; c++) for (int d = c+1; d < 5; d++)
            if (s.count({a,c}) && s.count({a,d}) && s.count({b,c}) && s.count({b,d})) { int ar = (b-a)*(d-c); if (!best || ar < best) best = ar; }
        if (Solution().minAreaRect(p) != best) { ok = false; cout << "FAIL 939 brute\n"; break; }
    }
    if (ok) cout << "OK 939\n";
}
