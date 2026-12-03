// LC 3464 Maximize the Distance Between Points on a Square
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxDistance(int side, vector<vector<int>>& points, int k) {
        // Unroll the boundary into a circle of length P = 4*side (clockwise from (0,0)).
        long long P = 4LL * side;
        vector<long long> a;
        for (auto& p : points) {
            long long x = p[0], y = p[1];
            if (x == 0) a.push_back(y);                         // left side, going up
            else if (y == side) a.push_back(side + x);          // top side, going right
            else if (x == side) a.push_back(3LL * side - y);    // right side, going down
            else a.push_back(4LL * side - x);                   // bottom side, going left
        }
        sort(a.begin(), a.end());
        int n = a.size();
        // With k >= 4 the answer is <= side, and for d <= side "Manhattan >= d" is the same as
        // "distance along the boundary (shorter way) >= d". So check greedily on the circle.
        auto ok = [&](long long d) {
            for (int s = 0; s < n; s++) {                       // try each point as the first pick
                long long cur = a[s]; int idx = s; bool good = true;
                for (int c = 1; c < k; c++) {
                    idx = lower_bound(a.begin() + idx + 1, a.end(), cur + d) - a.begin();   // nearest point >= d ahead
                    if (idx == n) { good = false; break; }
                    cur = a[idx];
                }
                if (good && cur - a[s] <= P - d) return true;  // gap closing the circle is also >= d
            }
            return false;
        };
        long long lo = 0, hi = side + 1;                        // ok(lo) true, ok(hi) false
        while (hi - lo > 1) {
            long long mid = (lo + hi) / 2;
            if (ok(mid)) lo = mid; else hi = mid;
        }
        return (int)lo;
    }
};
// ---- tests ----
int brute(vector<vector<int>>& p, int k) {
    int n = p.size(), best = 0;
    for (int m = 0; m < (1 << n); m++) {
        if (__builtin_popcount(m) != k) continue;
        int mn = INT_MAX;
        for (int i = 0; i < n; i++) if (m >> i & 1) for (int j = i + 1; j < n; j++) if (m >> j & 1) mn = min(mn, abs(p[i][0] - p[j][0]) + abs(p[i][1] - p[j][1]));
        best = max(best, mn);
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<vector<int>> p = {{0,2},{2,0},{2,2},{0,0}}; if (Solution().maxDistance(2, p, 4) != 2) { ok = false; cout << "FAIL 3464 ex1\n"; } }
    { vector<vector<int>> p = {{0,0},{1,2},{2,0},{2,2},{2,1}}; if (Solution().maxDistance(2, p, 4) != 1) { ok = false; cout << "FAIL 3464 ex2\n"; } }
    { vector<vector<int>> p = {{0,0},{0,1},{0,2},{1,2},{2,0},{2,2},{2,1}}; if (Solution().maxDistance(2, p, 5) != 1) { ok = false; cout << "FAIL 3464 ex3\n"; } }
    mt19937 rng(36);
    for (int t = 0; t < 400 && ok; t++) {
        int side = rng() % 5 + 1; vector<vector<int>> all;
        for (int x = 0; x <= side; x++) for (int y = 0; y <= side; y++) if (x == 0 || y == 0 || x == side || y == side) all.push_back({x, y});
        shuffle(all.begin(), all.end(), rng);
        int n = min((int)all.size(), (int)(rng() % 9 + 4)); all.resize(n);
        int k = rng() % (min(n, 7) - 3) + 4;
        if (Solution().maxDistance(side, all, k) != brute(all, k)) { ok = false; cout << "FAIL 3464 brute\n"; }
    }
    { int side = 1000000000; vector<vector<int>> p; set<long long> used;
      while (p.size() < 15000) { long long t = rng() % (4LL * side); if (used.count(t)) continue; used.insert(t);
        if (t < side) p.push_back({0, (int)t}); else if (t < 2LL * side) p.push_back({(int)(t - side), side}); else if (t < 3LL * side) p.push_back({side, (int)(3LL * side - t)}); else p.push_back({(int)(4LL * side - t), 0}); }
      auto t0 = clock(); Solution().maxDistance(side, p, 25);
      if ((double)(clock() - t0) / CLOCKS_PER_SEC > 2.0) { ok = false; cout << "FAIL 3464 slow\n"; } }
    if (ok) cout << "OK 3464\n";
}
