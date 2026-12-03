// LC 2959 Number of Possible Sets of Closing Branches
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int numberOfSets(int n, int maxDistance, vector<vector<int>>& roads) {
        const int INF = 1e9;
        vector<vector<int>> base(n, vector<int>(n, INF));      // shortest direct road between each pair
        for (int i = 0; i < n; i++) base[i][i] = 0;
        for (auto& r : roads) {
            base[r[0]][r[1]] = min(base[r[0]][r[1]], r[2]);
            base[r[1]][r[0]] = min(base[r[1]][r[0]], r[2]);
        }
        int count = 0;
        for (int keep = 0; keep < (1 << n); keep++) {          // every set of branches left open
            vector<vector<int>> d = base;
            for (int k = 0; k < n; k++) {                      // Floyd-Warshall through open branches only
                if (!(keep >> k & 1)) continue;
                for (int i = 0; i < n; i++)
                    for (int j = 0; j < n; j++)
                        if (d[i][k] + d[k][j] < d[i][j]) d[i][j] = d[i][k] + d[k][j];
            }
            bool ok = true;
            for (int i = 0; i < n && ok; i++)
                for (int j = 0; j < n && ok; j++)
                    if ((keep >> i & 1) && (keep >> j & 1) && d[i][j] > maxDistance) ok = false;
            count += ok;
        }
        return count;
    }
};
// ---- tests ----
int brute(int n, int maxD, vector<vector<int>>& roads) {   // Bellman-Ford style relaxation on the edge list
    int c = 0;
    for (int keep = 0; keep < (1 << n); keep++) {
        bool ok = true;
        for (int s = 0; s < n && ok; s++) {
            if (!(keep >> s & 1)) continue;
            vector<long long> d(n, LLONG_MAX / 4); d[s] = 0;
            for (int it = 0; it < n; it++) for (auto &r : roads) {
                int u = r[0], v = r[1]; if (!(keep >> u & 1) || !(keep >> v & 1)) continue;
                d[v] = min(d[v], d[u] + r[2]); d[u] = min(d[u], d[v] + r[2]);
            }
            for (int t = 0; t < n; t++) if ((keep >> t & 1) && d[t] > maxD) ok = false;
        }
        c += ok;
    }
    return c;
}
int main() {
    bool ok = true;
    { vector<vector<int>> r{{0,1,2},{1,2,10},{0,2,10}}; ok &= Solution().numberOfSets(3, 5, r) == 5; }
    { vector<vector<int>> r{{0,1,20},{0,1,10},{1,2,2},{0,2,2}}; ok &= Solution().numberOfSets(3, 5, r) == 7; }
    { vector<vector<int>> r{}; ok &= Solution().numberOfSets(1, 10, r) == 2; }
    if (!ok) { cout << "FAIL 2959 examples\n"; return 0; }
    mt19937 rng(109);
    for (int it = 0; it < 300; it++) {
        int n = 1 + rng() % 6; vector<vector<int>> r;
        for (int i = 1; i < n; i++) r.push_back({i, (int)(rng() % i), (int)(1 + rng() % 10)});   // keep it connected
        int extra = rng() % 6; for (int e = 0; e < extra && n > 1; e++) { int u = rng() % n, v = rng() % n; if (u != v) r.push_back({u, v, (int)(1 + rng() % 10)}); }
        int maxD = 1 + rng() % 20;
        if (Solution().numberOfSets(n, maxD, r) != brute(n, maxD, r)) { cout << "FAIL 2959 brute\n"; return 0; }
    }
    cout << "OK 2959\n";
}
