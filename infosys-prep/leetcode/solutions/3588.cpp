// LC 3588 Find Maximum Area of a Triangle
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // base parallel to one axis: points sharing coordinate a form the base, height is measured along b
    long long solve(const vector<vector<int>>& pts, int a, int b) {
        unordered_map<int, pair<int,int>> span;   // value of a -> (min b, max b) on that line
        int lo = INT_MAX, hi = INT_MIN;            // extreme values of a over all points
        for (auto& p : pts) {
            auto it = span.find(p[a]);
            if (it == span.end()) span[p[a]] = {p[b], p[b]};
            else { it->second.first = min(it->second.first, p[b]); it->second.second = max(it->second.second, p[b]); }
            lo = min(lo, p[a]); hi = max(hi, p[a]);
        }
        long long best = 0;
        for (auto& [v, mm] : span) {
            long long base = mm.second - mm.first;                       // longest base on this line
            long long height = max((long long)v - lo, (long long)hi - v);  // farthest third point
            best = max(best, base * height);
        }
        return best;
    }
public:
    long long maxArea(vector<vector<int>>& coords) {
        long long best = max(solve(coords, 0, 1), solve(coords, 1, 0));   // vertical base, horizontal base
        return best > 0 ? best : -1;
    }
};
// ---- tests ----
long long brute(vector<vector<int>>& c) {
    int n = c.size(); long long best = -1;
    for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) for (int k = j + 1; k < n; k++) {
        long long cr = llabs((long long)(c[j][0] - c[i][0]) * (c[k][1] - c[i][1]) - (long long)(c[j][1] - c[i][1]) * (c[k][0] - c[i][0]));
        if (cr == 0) continue;
        auto par = [&](int p, int q) { return c[p][0] == c[q][0] || c[p][1] == c[q][1]; };
        if (par(i, j) || par(j, k) || par(i, k)) best = max(best, cr);
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<vector<int>> c{{1,1},{1,2},{3,2},{3,3}}; ok &= Solution().maxArea(c) == 2; }
    { vector<vector<int>> c{{1,1},{2,2},{3,3}}; ok &= Solution().maxArea(c) == -1; }
    if (!ok) { cout << "FAIL 3588 examples\n"; return 0; }
    mt19937 rng(41);
    for (int it = 0; it < 500; it++) {
        int n = 1 + rng() % 9; set<pair<int,int>> s; int R = 1 + rng() % 6;
        while ((int)s.size() < min(n, R * R)) s.insert({1 + (int)(rng() % R), 1 + (int)(rng() % R)});
        vector<vector<int>> c; for (auto [x, y] : s) c.push_back({x, y});
        if (Solution().maxArea(c) != brute(c)) { cout << "FAIL 3588 brute\n"; return 0; }
    }
    cout << "OK 3588\n";
}
