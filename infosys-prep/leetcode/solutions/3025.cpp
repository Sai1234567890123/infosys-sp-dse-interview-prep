// LC 3025 Find the Number of Ways to Place People I
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int numberOfPairs(vector<vector<int>>& points) {
        // sort by x ascending, and for equal x by y descending: then A (upper-left) always comes before B
        sort(points.begin(), points.end(), [](const vector<int>& a, const vector<int>& b) {
            return a[0] != b[0] ? a[0] < b[0] : a[1] > b[1];
        });
        int n = points.size(), cnt = 0;
        for (int i = 0; i < n; i++) {
            int yA = points[i][1];
            int highest = INT_MIN;                 // highest y <= yA seen so far among points after A
            for (int j = i + 1; j < n; j++) {
                int yB = points[j][1];
                if (yB > yA) continue;             // B must not be above A
                // any earlier point with y in [yB, yA] lies inside the rectangle A..B
                if (yB > highest) { cnt++; highest = yB; }
            }
        }
        return cnt;
    }
};
// ---- tests ----
int brute(vector<vector<int>> p) {
    int n = p.size(), c = 0;
    for (int a = 0; a < n; a++) for (int b = 0; b < n; b++) {
        if (a == b) continue;
        if (!(p[a][0] <= p[b][0] && p[a][1] >= p[b][1])) continue;
        bool empty = true;
        for (int o = 0; o < n; o++) if (o != a && o != b && p[o][0] >= p[a][0] && p[o][0] <= p[b][0] && p[o][1] <= p[a][1] && p[o][1] >= p[b][1]) empty = false;
        if (empty) c++;
    }
    return c;
}
int main() {
    bool ok = true;
    auto chk = [&](vector<vector<int>> p, int exp) { int r = Solution().numberOfPairs(p); if (r != exp) { ok = false; cout << "got " << r << " exp " << exp << "\n"; } };
    chk({{1,1},{2,2},{3,3}}, 0);
    chk({{6,2},{4,4},{2,6}}, 2);
    chk({{3,1},{1,3},{1,1}}, 2);
    mt19937 rng(83);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 2 + rng() % 9; set<pair<int,int>> s; while ((int)s.size() < n) s.insert({rng() % 5, rng() % 5});
        vector<vector<int>> p; for (auto [x, y] : s) p.push_back({x, y}); shuffle(p.begin(), p.end(), rng);
        chk(p, brute(p));
    }
    cout << (ok ? "OK 3025" : "FAIL 3025") << "\n";
}
