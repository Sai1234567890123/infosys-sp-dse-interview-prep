// LC 1840 Maximum Building Height
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxBuilding(int n, vector<vector<int>>& restrictions) {
        vector<vector<int>> r = restrictions;
        r.push_back({1, 0});                       // building 1 must be height 0
        sort(r.begin(), r.end());
        int m = r.size();
        // left-to-right: a limit cannot exceed the previous limit plus the distance
        for (int i = 1; i < m; i++) r[i][1] = min(r[i][1], r[i - 1][1] + r[i][0] - r[i - 1][0]);
        // right-to-left: same from the other side, so every limit is now actually reachable
        for (int i = m - 2; i >= 0; i--) r[i][1] = min(r[i][1], r[i + 1][1] + r[i + 1][0] - r[i][0]);
        long long ans = 0;
        for (int i = 0; i + 1 < m; i++) {
            long long d = r[i + 1][0] - r[i][0], h1 = r[i][1], h2 = r[i + 1][1];
            // climb from both ends toward each other: peak = max(h1,h2) + (d - |h1-h2|) / 2
            ans = max(ans, max(h1, h2) + (d - llabs(h1 - h2)) / 2);
        }
        ans = max(ans, (long long)r[m - 1][1] + n - r[m - 1][0]); // free climb after the last limit
        return (int)ans;
    }
};
// ---- tests ----
int brute(int n, vector<vector<int>> r) { // height(i) = min over all limits of (limit + distance)
    r.push_back({1, 0}); int best = 0;
    for (int i = 1; i <= n; i++) { int h = INT_MAX; for (auto& v : r) h = min(h, v[1] + abs(i - v[0])); best = max(best, h); }
    return best;
}
int main() {
    bool ok = true;
    vector<int> ns = {5,6,10}; vector<vector<vector<int>>> rs = {{{2,1},{4,1}},{},{{5,3},{2,5},{7,4},{10,3}}}; vector<int> out = {2,5,5};
    for (int i = 0; i < 3; i++) if (Solution().maxBuilding(ns[i], rs[i]) != out[i]) { ok = false; cout << "FAIL 1840 ex" << i + 1 << "\n"; }
    mt19937 rng(3);
    for (int it = 0; it < 500 && ok; it++) {
        int n = rng() % 12 + 2; vector<int> ids; for (int i = 2; i <= n; i++) if (rng() % 2) ids.push_back(i);
        vector<vector<int>> r; for (int id : ids) r.push_back({id, (int)(rng() % 8)});
        shuffle(r.begin(), r.end(), rng);
        if (Solution().maxBuilding(n, r) != brute(n, r)) { ok = false; cout << "FAIL 1840 brute\n"; }
    }
    if (ok) cout << "OK 1840\n";
}
