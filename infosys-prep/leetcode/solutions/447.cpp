// LC 447 Number of Boomerangs
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int numberOfBoomerangs(vector<vector<int>>& points) {
        int n = points.size(), ans = 0;
        for (int i = 0; i < n; i++) {                       // i = the middle point of the tuple
            unordered_map<int, int> cnt;                    // squared distance -> how many points at that distance
            for (int j = 0; j < n; j++) {
                if (j == i) continue;
                int dx = points[i][0] - points[j][0], dy = points[i][1] - points[j][1];
                int d = dx * dx + dy * dy;                  // squared distance: exact, no sqrt
                ans += 2 * cnt[d];                          // pair j with every earlier equal-distance point, both orders
                cnt[d]++;
            }
        }
        return ans;
    }
};
// ---- tests ----
int brute(vector<vector<int>> p) {
    int n = p.size(), c = 0;
    auto d = [&](int a, int b) { int x = p[a][0] - p[b][0], y = p[a][1] - p[b][1]; return x * x + y * y; };
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) for (int k = 0; k < n; k++)
        if (i != j && i != k && j != k && d(i, j) == d(i, k)) c++;
    return c;
}
int main() {
    bool ok = true;
    { vector<vector<int>> p{{0,0},{1,0},{2,0}}; ok &= Solution().numberOfBoomerangs(p) == 2; }
    { vector<vector<int>> p{{1,1},{2,2},{3,3}}; ok &= Solution().numberOfBoomerangs(p) == 2; }
    { vector<vector<int>> p{{1,1}}; ok &= Solution().numberOfBoomerangs(p) == 0; }
    mt19937 rng(447);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 9; set<pair<int,int>> s;
        while ((int)s.size() < n) s.insert({(int)(rng() % 7) - 3, (int)(rng() % 7) - 3});
        vector<vector<int>> p; for (auto [x, y] : s) p.push_back({x, y});
        if (Solution().numberOfBoomerangs(p) != brute(p)) { ok = false; cout << "FAIL 447 brute\n"; }
    }
    cout << (ok ? "OK 447" : "FAIL 447") << "\n";
}
