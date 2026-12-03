// LC 1937 Maximum Number of Points with Cost
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long maxPoints(vector<vector<int>>& points) {
        int m = points.size(), n = points[0].size();
        vector<long long> dp(points[0].begin(), points[0].end()); // best total ending at each column
        for (int r = 1; r < m; r++) {
            vector<long long> L(n), R(n), nd(n);
            // L[c] = max over j <= c of dp[j] - (c - j): carry the best from the left, losing 1 per step
            L[0] = dp[0];
            for (int c = 1; c < n; c++) L[c] = max(L[c - 1] - 1, dp[c]);
            // R[c] = max over j >= c of dp[j] - (j - c)
            R[n - 1] = dp[n - 1];
            for (int c = n - 2; c >= 0; c--) R[c] = max(R[c + 1] - 1, dp[c]);
            for (int c = 0; c < n; c++) nd[c] = max(L[c], R[c]) + points[r][c];
            dp = nd;
        }
        return *max_element(dp.begin(), dp.end());
    }
};
// ---- tests ----
long long brute(vector<vector<int>>& p) { int m = p.size(), n = p[0].size(); vector<long long> dp(p[0].begin(), p[0].end());
    for (int r = 1; r < m; r++) { vector<long long> nd(n, LLONG_MIN); for (int c = 0; c < n; c++) for (int j = 0; j < n; j++) nd[c] = max(nd[c], dp[j] - abs(c - j) + p[r][c]); dp = nd; }
    return *max_element(dp.begin(), dp.end()); }
int main() {
    bool ok = true;
    vector<vector<vector<int>>> in = {{{1,2,3},{1,5,1},{3,1,1}},{{1,5},{2,3},{4,2}}}; vector<long long> out = {9,11};
    for (int i = 0; i < 2; i++) if (Solution().maxPoints(in[i]) != out[i]) { ok = false; cout << "FAIL 1937 ex" << i + 1 << "\n"; }
    mt19937 rng(18);
    for (int it = 0; it < 400 && ok; it++) {
        int m = rng() % 5 + 1, n = rng() % 6 + 1; vector<vector<int>> p(m, vector<int>(n)); for (auto& row : p) for (auto& x : row) x = rng() % 10;
        if (Solution().maxPoints(p) != brute(p)) { ok = false; cout << "FAIL 1937 brute\n"; }
    }
    if (ok) cout << "OK 1937\n";
}
