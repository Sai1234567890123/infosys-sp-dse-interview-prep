// LC 3382 Maximum Area Rectangle With Point Constraints II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long maxRectangleArea(vector<int>& xCoord, vector<int>& yCoord) {
        int n = xCoord.size();
        vector<pair<int, int>> pts(n);
        for (int i = 0; i < n; i++) pts[i] = {xCoord[i], yCoord[i]};
        // nextUp[p] = next point above p in the same column, nextRight[p] = next point to the right in the same row
        map<pair<int, int>, pair<int, int>> nextUp, nextRight;
        sort(pts.begin(), pts.end());                    // by x, then y
        for (int i = 0; i + 1 < n; i++) if (pts[i].first == pts[i + 1].first) nextUp[pts[i]] = pts[i + 1];
        auto byY = pts;
        sort(byY.begin(), byY.end(), [](auto& a, auto& b) { return make_pair(a.second, a.first) < make_pair(b.second, b.first); });
        for (int i = 0; i + 1 < n; i++) if (byY[i].second == byY[i + 1].second) nextRight[byY[i]] = byY[i + 1];
        set<pair<int, int>> all(pts.begin(), pts.end());
        // candidate rectangle for each bottom-left corner: its left side and bottom side must be empty,
        // so the other corners are forced to be the nearest points up and right
        vector<array<int, 4>> cand;                      // x1, y1, x2, y2
        for (auto& p : pts) {
            auto up = nextUp.find(p), rt = nextRight.find(p);
            if (up == nextUp.end() || rt == nextRight.end()) continue;
            int x1 = p.first, y1 = p.second, x2 = rt->second.first, y2 = up->second.second;
            if (all.count({x2, y2})) cand.push_back({x1, y1, x2, y2});
        }
        if (cand.empty()) return -1;
        // offline count of points in each closed rectangle: sweep x, Fenwick tree over compressed y
        vector<int> ys(yCoord.begin(), yCoord.end());
        sort(ys.begin(), ys.end()); ys.erase(unique(ys.begin(), ys.end()), ys.end());
        int Y = ys.size();
        vector<int> bit(Y + 1, 0);
        auto add = [&](int i) { for (i++; i <= Y; i += i & -i) bit[i]++; };
        auto sum = [&](int i) { int s = 0; for (i++; i > 0; i -= i & -i) s += bit[i]; return s; };   // y index <= i
        auto yIdx = [&](int y) { return int(lower_bound(ys.begin(), ys.end(), y) - ys.begin()); };
        // query (x, k, sign): add sign * (#points with x' <= x and y' in [y1, y2]) to cand[k]
        vector<array<int, 3>> qs;
        for (int k = 0; k < (int)cand.size(); k++) { qs.push_back({cand[k][2], k, 1}); qs.push_back({cand[k][0] - 1, k, -1}); }
        sort(qs.begin(), qs.end());
        vector<int> cnt(cand.size(), 0);
        int pi = 0;
        for (auto& [x, k, sign] : qs) {
            while (pi < n && pts[pi].first <= x) add(yIdx(pts[pi++].second));
            int lo = yIdx(cand[k][1]), hi = yIdx(cand[k][3]);
            cnt[k] += sign * (sum(hi) - (lo > 0 ? sum(lo - 1) : 0));
        }
        long long best = -1;
        for (int k = 0; k < (int)cand.size(); k++)
            if (cnt[k] == 4)                             // only the four corners: nothing inside or on the border
                best = max(best, (long long)(cand[k][2] - cand[k][0]) * (cand[k][3] - cand[k][1]));
        return best;
    }
};
// ---- tests ----
long long brute(vector<int> xs, vector<int> ys) {
    int n = xs.size(); set<pair<int,int>> s; for (int i = 0; i < n; i++) s.insert({xs[i], ys[i]});
    long long best = -1;
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) {
        int x1 = xs[i], y1 = ys[i], x2 = xs[j], y2 = ys[j];
        if (x1 >= x2 || y1 >= y2 || !s.count({x1, y2}) || !s.count({x2, y1})) continue;
        int c = 0; for (int t = 0; t < n; t++) if (xs[t] >= x1 && xs[t] <= x2 && ys[t] >= y1 && ys[t] <= y2) c++;
        if (c == 4) best = max(best, (long long)(x2 - x1) * (y2 - y1));
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> x{1,1,3,3}, y{1,3,1,3}; ok &= Solution().maxRectangleArea(x, y) == 4; }
    { vector<int> x{1,1,3,3,2}, y{1,3,1,3,2}; ok &= Solution().maxRectangleArea(x, y) == -1; }
    { vector<int> x{1,1,3,3,1,3}, y{1,3,1,3,2,2}; ok &= Solution().maxRectangleArea(x, y) == 2; }
    { vector<int> x{0,0,80000000,80000000}, y{0,80000000,0,80000000}; ok &= Solution().maxRectangleArea(x, y) == 6400000000000000LL; }
    mt19937 rng(40);
    for (int it = 0; it < 500 && ok; it++) {
        int G = 2 + rng() % 5, n = 1 + rng() % 14; set<pair<int,int>> s;
        while ((int)s.size() < min(n, G * G)) s.insert({(int)(rng() % G), (int)(rng() % G)});
        vector<int> x, y; for (auto [a, b] : s) { x.push_back(a); y.push_back(b); }
        vector<int> idx(x.size()); iota(idx.begin(), idx.end(), 0); shuffle(idx.begin(), idx.end(), rng);
        vector<int> x2, y2; for (int i : idx) { x2.push_back(x[i]); y2.push_back(y[i]); }
        if (Solution().maxRectangleArea(x2, y2) != brute(x2, y2)) ok = false;
    }
    cout << (ok ? "OK 3382" : "FAIL 3382") << "\n";
}
