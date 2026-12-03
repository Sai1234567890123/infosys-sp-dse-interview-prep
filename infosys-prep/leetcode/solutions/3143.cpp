// LC 3143 Maximum Points Inside the Square
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxPointsInsideSquare(vector<vector<int>>& points, string s) {
        // a point is inside the square of half-side r iff max(|x|,|y|) <= r
        vector<int> first(26, INT_MAX);   // smallest distance per tag
        int limit = INT_MAX;              // r must stay below the 2nd smallest distance of every tag
        for (size_t i = 0; i < points.size(); i++) {
            int d = max(abs(points[i][0]), abs(points[i][1])), c = s[i] - 'a';
            if (d < first[c]) { limit = min(limit, first[c]); first[c] = d; }
            else limit = min(limit, d);
        }
        int cnt = 0;
        for (auto& p : points) if (max(abs(p[0]), abs(p[1])) < limit) cnt++;
        return cnt;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](vector<vector<int>> p, string s, int exp) { int r = Solution().maxPointsInsideSquare(p, s); if (r != exp) { ok = false; printf("FAIL 3143 got %d exp %d\n", r, exp); } };
    chk({{2,2},{-1,-2},{-4,4},{-3,1},{3,-3}}, "abdca", 2); chk({{1,1},{-2,-2},{-2,2}}, "abb", 1); chk({{1,1},{-1,-1},{2,-2}}, "ccd", 0);
    mt19937 rng(5);
    for (int t = 0; t < 400; t++) {
        int n = rng() % 8 + 1; set<pair<int,int>> used; vector<vector<int>> p; string s;
        while ((int)p.size() < n) { int x = (int)(rng() % 9) - 4, y = (int)(rng() % 9) - 4; if (used.insert({x, y}).second) { p.push_back({x, y}); s += char('a' + rng() % 3); } }
        int best = 0;
        for (int r = 0; r <= 4; r++) { set<char> seen; int c = 0; bool good = true;
            for (int i = 0; i < n; i++) if (max(abs(p[i][0]), abs(p[i][1])) <= r) { if (!seen.insert(s[i]).second) good = false; c++; }
            if (good) best = max(best, c); }
        chk(p, s, best);
    }
    if (ok) puts("OK 3143");
}
