// LC 1029 Two City Scheduling
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int twoCitySchedCost(vector<vector<int>>& costs) {
        // sort by how much cheaper city A is than city B
        sort(costs.begin(), costs.end(), [](const vector<int>& x, const vector<int>& y) {
            return x[0] - x[1] < y[0] - y[1];
        });
        int n = costs.size() / 2, total = 0;
        for (int i = 0; i < n; i++) total += costs[i][0];          // first half -> A
        for (int i = n; i < 2 * n; i++) total += costs[i][1];      // second half -> B
        return total;
    }
};
// ---- tests ----
int brute(vector<vector<int>> c) {
    int m = c.size(), best = INT_MAX;
    for (int s = 0; s < (1 << m); s++) if (__builtin_popcount(s) == m / 2) {
        int t = 0; for (int i = 0; i < m; i++) t += (s >> i & 1) ? c[i][0] : c[i][1]; best = min(best, t);
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<vector<int>> c{{10,20},{30,200},{400,50},{30,20}}; ok &= Solution().twoCitySchedCost(c) == 110; }
    { vector<vector<int>> c{{259,770},{448,54},{926,667},{184,139},{840,118},{577,469}}; ok &= Solution().twoCitySchedCost(c) == 1859; }
    { vector<vector<int>> c{{515,563},{451,713},{537,709},{343,819},{855,779},{457,60},{650,359},{631,42}}; ok &= Solution().twoCitySchedCost(c) == 3086; }
    mt19937 rng(1029);
    for (int it = 0; it < 400 && ok; it++) {
        int m = 2 * (1 + rng() % 5); vector<vector<int>> c(m); for (auto &x : c) x = {1 + (int)(rng() % 50), 1 + (int)(rng() % 50)};
        int exp = brute(c); if (Solution().twoCitySchedCost(c) != exp) ok = false;
    }
    cout << (ok ? "OK 1029" : "FAIL 1029") << "\n";
}
