// LC 2406 Divide Intervals Into Minimum Number of Groups
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minGroups(vector<vector<int>>& intervals) {
        // answer = largest number of intervals covering one point (sweep over +1/-1 events)
        vector<pair<int, int>> ev;
        for (auto &in : intervals) {
            ev.push_back({in[0], +1});
            ev.push_back({in[1] + 1, -1});      // inclusive end: the interval stops covering at right+1
        }
        sort(ev.begin(), ev.end());              // at equal times -1 sorts before +1
        int cur = 0, best = 0;
        for (auto &e : ev) { cur += e.second; best = max(best, cur); }
        return best;
    }
};
// ---- tests ----
bool assign(const vector<vector<int>>& in, size_t i, int g, vector<int>& grp) {
    if (i == in.size()) return true;
    for (int c = 0; c < g; c++) {
        bool okc = true;
        for (size_t j = 0; j < i; j++) if (grp[j] == c && !(in[j][1] < in[i][0] || in[i][1] < in[j][0])) okc = false;
        if (okc) { grp[i] = c; if (assign(in, i + 1, g, grp)) return true; }
    }
    return false;
}
int brute(const vector<vector<int>>& in) {
    for (int g = 1;; g++) { vector<int> grp(in.size()); if (assign(in, 0, g, grp)) return g; }
}
int main() {
    bool ok = true;
    { vector<vector<int>> a{{5,10},{6,8},{1,5},{2,3},{1,10}}; ok &= Solution().minGroups(a) == 3; }
    { vector<vector<int>> a{{1,3},{5,6},{8,10},{11,13}}; ok &= Solution().minGroups(a) == 1; }
    if (!ok) cout << "FAIL 2406 example\n";
    mt19937 rng(83);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 7; vector<vector<int>> a(n);
        for (auto &v : a) { int l = 1 + rng() % 10; v = {l, l + (int)(rng() % 4)}; }
        auto c = a;
        if (Solution().minGroups(c) != brute(a)) { ok = false; cout << "FAIL 2406 brute\n"; }
    }
    if (ok) cout << "OK 2406\n";
}
