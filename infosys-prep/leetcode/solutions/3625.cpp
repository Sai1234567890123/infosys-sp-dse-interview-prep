// LC 3625 Count Number of Trapezoids II
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // number of pairs among equal keys, minus pairs among equal (key, sub) combos
    static long long pairsEqual(vector<long long>& keys) {
        sort(keys.begin(), keys.end());
        long long res = 0;
        for (size_t i = 0, j; i < keys.size(); i = j) {
            j = i; while (j < keys.size() && keys[j] == keys[i]) j++;
            long long c = j - i; res += c * (c - 1) / 2;
        }
        return res;
    }
public:
    int countTrapezoids(vector<vector<int>>& points) {
        int n = points.size();
        vector<long long> bySlope, bySlopeLine, byMid, byMidSlope;
        for (int i = 0; i < n; i++)
            for (int j = i + 1; j < n; j++) {
                int x1 = points[i][0], y1 = points[i][1], x2 = points[j][0], y2 = points[j][1];
                int dx = x2 - x1, dy = y2 - y1, g = __gcd(abs(dx), abs(dy));
                dx /= g; dy /= g;
                if (dx < 0 || (dx == 0 && dy < 0)) { dx = -dx; dy = -dy; }   // one direction per slope
                long long slope = (long long)(dx + 2000) * 4001 + (dy + 2000);
                long long line = (long long)dy * x1 - (long long)dx * y1;      // same for all points on the line
                long long mid = (long long)(x1 + x2 + 2000) * 4001 + (y1 + y2 + 2000);
                bySlope.push_back(slope);
                bySlopeLine.push_back(slope * 10000000LL + line + 5000000);
                byMid.push_back(mid);
                byMidSlope.push_back(mid * 20000000LL + slope);
            }
        // pairs of parallel segments on different lines: each such pair is a trapezoid's parallel sides
        long long parallel = pairsEqual(bySlope) - pairsEqual(bySlopeLine);
        // parallelograms were counted twice (two parallel pairs): their diagonals share a midpoint
        long long parallelograms = pairsEqual(byMid) - pairsEqual(byMidSlope);
        return (int)(parallel - parallelograms);
    }
};
// ---- tests ----
typedef long long ll;
ll cross(vector<int>& o, vector<int>& a, vector<int>& b) { return (ll)(a[0] - o[0]) * (b[1] - o[1]) - (ll)(a[1] - o[1]) * (b[0] - o[0]); }
int brute(vector<vector<int>>& p) {
    int n = p.size(), c = 0;
    for (int a = 0; a < n; a++) for (int b = a + 1; b < n; b++) for (int d = b + 1; d < n; d++) for (int e = d + 1; e < n; e++) {
        vector<vector<int>> q = {p[a], p[b], p[d], p[e]};
        // try every cyclic order; convex quadrilateral iff all turns strictly same sign
        vector<int> idx = {0, 1, 2, 3}; bool found = false;
        do {
            if (idx[0] != 0) continue;
            int pos = 0, neg = 0;
            for (int i = 0; i < 4; i++) { ll cr = cross(q[idx[i]], q[idx[(i + 1) % 4]], q[idx[(i + 2) % 4]]); if (cr > 0) pos++; else if (cr < 0) neg++; }
            if (pos == 4 || neg == 4) {
                auto par = [&](int i, int j, int k, int l) { return (ll)(q[j][0] - q[i][0]) * (q[l][1] - q[k][1]) - (ll)(q[j][1] - q[i][1]) * (q[l][0] - q[k][0]) == 0; };
                if (par(idx[0], idx[1], idx[2], idx[3]) || par(idx[1], idx[2], idx[3], idx[0])) found = true;
            }
        } while (!found && next_permutation(idx.begin(), idx.end()));
        if (found) c++;
    }
    return c;
}
int main() {
    bool ok = true;
    { vector<vector<int>> p = {{-3,2},{3,0},{2,3},{3,2},{2,-3}}; if (Solution().countTrapezoids(p) != 2) { ok = false; cout << "FAIL 3625 ex1\n"; } }
    { vector<vector<int>> p = {{0,0},{1,0},{0,1},{2,1}}; if (Solution().countTrapezoids(p) != 1) { ok = false; cout << "FAIL 3625 ex2\n"; } }
    mt19937 rng(25);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 6 + 4; set<pair<int,int>> s; while ((int)s.size() < n) s.insert({(int)(rng() % 5) - 2, (int)(rng() % 5) - 2});
        vector<vector<int>> p; for (auto [x, y] : s) p.push_back({x, y});
        if (Solution().countTrapezoids(p) != brute(p)) { ok = false; cout << "FAIL 3625 brute\n"; }
    }
    { vector<vector<int>> p; for (int i = 0; i < 500; i++) p.push_back({(int)(rng() % 2001) - 1000, (int)(rng() % 2001) - 1000});
      auto t0 = clock(); Solution().countTrapezoids(p); if ((double)(clock() - t0) / CLOCKS_PER_SEC > 1.0) { ok = false; cout << "FAIL 3625 slow\n"; } }
    if (ok) cout << "OK 3625\n";
}
