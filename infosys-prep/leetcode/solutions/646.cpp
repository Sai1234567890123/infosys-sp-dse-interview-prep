// LC 646 Maximum Length of Pair Chain
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int findLongestChain(vector<vector<int>>& pairs) {
        // activity selection: sort by right end, always take the pair that ends earliest
        sort(pairs.begin(), pairs.end(), [](const vector<int>& x, const vector<int>& y) { return x[1] < y[1]; });
        int count = 0, lastEnd = INT_MIN;
        for (auto &p : pairs)
            if (p[0] > lastEnd) { count++; lastEnd = p[1]; }   // chain needs strictly b < c
        return count;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](vector<vector<int>> v, int exp) { int r = Solution().findLongestChain(v); if (r != exp) { ok = false; printf("FAIL 646 got %d exp %d\n", r, exp); } };
    chk({{1,2},{2,3},{3,4}}, 2); chk({{1,2},{7,8},{4,5}}, 3);
    mt19937 rng(18);
    for (int t = 0; t < 300; t++) {   // brute: every subset, check it can be ordered into a chain
        int n = rng() % 8 + 1; vector<vector<int>> v(n); for (auto &p : v) { int a = rng() % 10, b = a + 1 + rng() % 4; p = {a, b}; }
        int best = 0;
        for (int m = 1; m < (1 << n); m++) { vector<vector<int>> s; for (int i = 0; i < n; i++) if (m >> i & 1) s.push_back(v[i]);
            sort(s.begin(), s.end()); bool good = true; for (size_t i = 1; i < s.size(); i++) if (s[i - 1][1] >= s[i][0]) good = false;
            if (good) best = max(best, (int)s.size()); }
        chk(v, best);
    }
    if (ok) puts("OK 646");
}
