// LC 56 Merge Intervals
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<vector<int>> merge(vector<vector<int>>& intervals) {
        sort(intervals.begin(), intervals.end());          // by start
        vector<vector<int>> res;
        for (auto &iv : intervals) {
            if (!res.empty() && iv[0] <= res.back()[1])     // overlaps (touching counts)
                res.back()[1] = max(res.back()[1], iv[1]);
            else
                res.push_back(iv);
        }
        return res;
    }
};
// ---- tests ----
vector<vector<int>> brute(vector<vector<int>> v) {
    // mark covered half-steps on a small line: point 2x and segments 2x..2y
    vector<int> cov(64, 0);
    for (auto &iv : v) for (int x = 2 * iv[0]; x <= 2 * iv[1]; x++) cov[x] = 1;
    vector<vector<int>> r;
    for (int x = 0; x < 64; x++) if (cov[x] && (x == 0 || !cov[x - 1])) {
        int y = x; while (y + 1 < 64 && cov[y + 1]) y++;
        r.push_back({x / 2, y / 2});
    }
    return r;
}
int main() {
    bool ok = true;
    { vector<vector<int>> a{{1,3},{2,6},{8,10},{15,18}}; ok &= Solution().merge(a) == vector<vector<int>>{{1,6},{8,10},{15,18}}; }
    { vector<vector<int>> a{{1,4},{4,5}}; ok &= Solution().merge(a) == vector<vector<int>>{{1,5}}; }
    mt19937 rng(56);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 6; vector<vector<int>> a(n);
        for (auto &iv : a) { int s = rng() % 25, e = s + rng() % 6; if (e > 30) e = 30; iv = {s, e}; }
        auto exp = brute(a); auto got = Solution().merge(a);
        if (got != exp) ok = false;
    }
    cout << (ok ? "OK 56" : "FAIL 56") << "\n";
}
