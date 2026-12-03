// LC 1947 Maximum Compatibility Score Sum
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxCompatibilitySum(vector<vector<int>>& students, vector<vector<int>>& mentors) {
        int m = students.size(), n = students[0].size();
        vector<vector<int>> score(m, vector<int>(m, 0));   // score[s][t] = matching answers
        for (int s = 0; s < m; s++)
            for (int t = 0; t < m; t++)
                for (int q = 0; q < n; q++) score[s][t] += students[s][q] == mentors[t][q];
        // dp[mask] = best sum when students 0..popcount(mask)-1 got exactly the mentors in mask
        vector<int> dp(1 << m, -1);
        dp[0] = 0;
        for (int mask = 0; mask < (1 << m); mask++) {
            if (dp[mask] < 0) continue;
            int s = __builtin_popcount(mask);              // next student to place
            if (s == m) continue;
            for (int t = 0; t < m; t++)
                if (!(mask >> t & 1))
                    dp[mask | 1 << t] = max(dp[mask | 1 << t], dp[mask] + score[s][t]);
        }
        return dp[(1 << m) - 1];
    }
};
// ---- tests ----
int brute(const vector<vector<int>>& S, const vector<vector<int>>& M) {
    int m = S.size(), best = 0; vector<int> p(m); iota(p.begin(), p.end(), 0);
    do { int s = 0; for (int i = 0; i < m; i++) for (size_t q = 0; q < S[i].size(); q++) s += S[i][q] == M[p[i]][q]; best = max(best, s); } while (next_permutation(p.begin(), p.end()));
    return best;
}
int main() {
    bool ok = true;
    { vector<vector<int>> s{{1,1,0},{1,0,1},{0,0,1}}, t{{1,0,0},{0,0,1},{1,1,0}}; ok &= Solution().maxCompatibilitySum(s, t) == 8; }
    { vector<vector<int>> s{{0,0},{0,0},{0,0}}, t{{1,1},{1,1},{1,1}}; ok &= Solution().maxCompatibilitySum(s, t) == 0; }
    mt19937 rng(47);
    for (int it = 0; it < 300 && ok; it++) {
        int m = 1 + rng() % 6, n = 1 + rng() % 8; vector<vector<int>> s(m, vector<int>(n)), t(m, vector<int>(n));
        for (auto &r : s) for (auto &x : r) x = rng() % 2;
        for (auto &r : t) for (auto &x : r) x = rng() % 2;
        if (Solution().maxCompatibilitySum(s, t) != brute(s, t)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 1947" : "FAIL 1947") << "\n";
}
