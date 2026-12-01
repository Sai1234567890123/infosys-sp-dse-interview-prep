// LC 624 Maximum Distance in Arrays
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxDistance(vector<vector<int>>& arrays) {
        int lo = arrays[0].front(), hi = arrays[0].back(), best = 0;
        for (size_t i = 1; i < arrays.size(); i++) {
            int a = arrays[i].front(), b = arrays[i].back();
            // pair this array only with earlier arrays, so the two numbers come from different arrays
            best = max({best, b - lo, hi - a});
            lo = min(lo, a);
            hi = max(hi, b);
        }
        return best;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](vector<vector<int>> v, int exp) { int r = Solution().maxDistance(v); if (r != exp) { ok = false; printf("FAIL 624 got %d exp %d\n", r, exp); } };
    chk({{1,2,3},{4,5},{1,2,3}}, 4); chk({{1},{1}}, 0);
    mt19937 rng(25);
    for (int t = 0; t < 400; t++) {   // brute: all pairs of arrays and elements
        int m = rng() % 5 + 2; vector<vector<int>> v(m); for (auto &a : v) { int k = rng() % 3 + 1; for (int j = 0; j < k; j++) a.push_back((int)(rng() % 21) - 10); sort(a.begin(), a.end()); }
        int best = 0; for (int i = 0; i < m; i++) for (int j = 0; j < m; j++) if (i != j) for (int x : v[i]) for (int y : v[j]) best = max(best, abs(x - y));
        chk(v, best);
    }
    if (ok) puts("OK 624");
}
