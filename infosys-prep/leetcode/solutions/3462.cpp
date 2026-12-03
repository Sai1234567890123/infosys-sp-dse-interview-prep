// LC 3462 Maximum Sum With at Most K Elements
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long maxSum(vector<vector<int>>& grid, vector<int>& limits, int k) {
        vector<int> pool;
        for (int i = 0; i < (int)grid.size(); i++) {
            vector<int> row = grid[i];
            sort(row.rbegin(), row.rend());
            for (int j = 0; j < limits[i]; j++) pool.push_back(row[j]);   // only a row's best limits[i] can ever be used
        }
        sort(pool.rbegin(), pool.rend());
        long long sum = 0;
        for (int j = 0; j < k && j < (int)pool.size(); j++) sum += pool[j];   // then the k largest overall
        return sum;
    }
};
// ---- tests ----
long long brute(vector<vector<int>> g, vector<int>& lim, int k) {   // knapsack over rows
    vector<long long> dp(k + 1, LLONG_MIN); dp[0] = 0;
    for (int i = 0; i < (int)g.size(); i++) {
        sort(g[i].rbegin(), g[i].rend()); vector<long long> nd = dp;
        for (int c = 0; c <= k; c++) if (dp[c] != LLONG_MIN) { long long s = 0;
            for (int t = 1; t <= lim[i] && c + t <= k; t++) { s += g[i][t-1]; nd[c + t] = max(nd[c + t], dp[c] + s); } }
        dp = nd;
    }
    return *max_element(dp.begin(), dp.end());
}
int main() {
    bool ok = true;
    { Solution s; vector<vector<int>> g = {{1,2},{3,4}}; vector<int> l = {1,2}; if (s.maxSum(g, l, 2) != 7) { ok = false; cout << "FAIL 3462 ex1\n"; } }
    { Solution s; vector<vector<int>> g = {{5,3,7},{8,2,6}}; vector<int> l = {2,2}; if (s.maxSum(g, l, 3) != 21) { ok = false; cout << "FAIL 3462 ex2\n"; } }
    mt19937 rng(3462);
    for (int it = 0; it < 500 && ok; it++) {
        int n = rng() % 4 + 1, m = rng() % 4 + 1; vector<vector<int>> g(n, vector<int>(m)); vector<int> l(n); int tot = 0;
        for (auto& r : g) for (int& x : r) x = rng() % 10;
        for (int& x : l) { x = rng() % (m + 1); tot += x; }
        int k = rng() % (min(n * m, tot) + 1);
        Solution s; if (s.maxSum(g, l, k) != brute(g, l, k)) { ok = false; cout << "FAIL 3462 brute\n"; }
    }
    if (ok) cout << "OK 3462\n";
}
