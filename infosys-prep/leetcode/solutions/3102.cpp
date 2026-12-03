// LC 3102 Minimize Manhattan Distances
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumDistance(vector<vector<int>>& points) {
        // with u = x + y and v = x - y, Manhattan distance = max(|du|, |dv|),
        // so the largest distance = max(maxU - minU, maxV - minV)
        multiset<int> U, V;
        for (auto& p : points) { U.insert(p[0] + p[1]); V.insert(p[0] - p[1]); }
        int best = INT_MAX;
        for (auto& p : points) {                       // try removing each point
            int u = p[0] + p[1], v = p[0] - p[1];
            U.erase(U.find(u)); V.erase(V.find(v));
            int d = max(*U.rbegin() - *U.begin(), *V.rbegin() - *V.begin());
            best = min(best, d);
            U.insert(u); V.insert(v);
        }
        return best;
    }
};
// ---- tests ----
int brute(vector<vector<int>>& p) {
    int n = p.size(), best = INT_MAX;
    for (int r = 0; r < n; r++) { int mx = 0; for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) if (i != r && j != r) mx = max(mx, abs(p[i][0] - p[j][0]) + abs(p[i][1] - p[j][1])); best = min(best, mx); }
    return best;
}
int main() {
    bool ok = true;
    { vector<vector<int>> p{{3,10},{5,15},{10,2},{4,4}}; ok &= Solution().minimumDistance(p) == 12; }
    { vector<vector<int>> p{{1,1},{1,1},{1,1}}; ok &= Solution().minimumDistance(p) == 0; }
    if (!ok) { cout << "FAIL 3102 examples\n"; return 0; }
    mt19937 rng(137);
    for (int it = 0; it < 400; it++) {
        int n = 3 + rng() % 10; vector<vector<int>> p(n); for (auto &v : p) v = {(int)(1 + rng() % 20), (int)(1 + rng() % 20)};
        if (Solution().minimumDistance(p) != brute(p)) { cout << "FAIL 3102 brute\n"; return 0; }
    }
    cout << "OK 3102\n";
}
