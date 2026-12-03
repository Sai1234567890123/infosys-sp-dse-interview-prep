// LC 3332 Maximum Points Tourist Can Earn
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxScore(int n, int k, vector<vector<int>>& stayScore, vector<vector<int>>& travelScore) {
        // dp[c] = best points after the days processed so far, ending in city c
        vector<int> dp(n, 0);                       // any start city, 0 points before day 0
        for (int day = 0; day < k; day++) {
            vector<int> nd(n, 0);
            for (int c = 0; c < n; c++) {
                nd[c] = dp[c] + stayScore[day][c];              // stay in c today
                for (int p = 0; p < n; p++)                     // or travel p -> c today
                    if (p != c) nd[c] = max(nd[c], dp[p] + travelScore[p][c]);
            }
            dp = nd;
        }
        return *max_element(dp.begin(), dp.end());
    }
};
// ---- tests ----
int brute(int n, int k, vector<vector<int>>& st, vector<vector<int>>& tr, int day, int cur) {
    if (day == k) return 0;
    int best = st[day][cur] + brute(n, k, st, tr, day + 1, cur);
    for (int d = 0; d < n; d++) if (d != cur) best = max(best, tr[cur][d] + brute(n, k, st, tr, day + 1, d));
    return best;
}
int main() {
    bool ok = true;
    { vector<vector<int>> s = {{2,3}}, t = {{0,2},{1,0}}; if (Solution().maxScore(2, 1, s, t) != 3) { ok = false; cout << "FAIL 3332 ex1\n"; } }
    { vector<vector<int>> s = {{3,4,2},{2,1,2}}, t = {{0,2,1},{2,0,4},{3,2,0}}; if (Solution().maxScore(3, 2, s, t) != 8) { ok = false; cout << "FAIL 3332 ex2\n"; } }
    mt19937 rng(3332);
    for (int it = 0; it < 300 && ok; it++) {
        int n = rng() % 4 + 1, k = rng() % 5 + 1; vector<vector<int>> s(k, vector<int>(n)), t(n, vector<int>(n));
        for (auto& r : s) for (auto& x : r) x = rng() % 10 + 1;
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) t[i][j] = i == j ? 0 : rng() % 11;
        int b = 0; for (int c = 0; c < n; c++) b = max(b, brute(n, k, s, t, 0, c));
        if (Solution().maxScore(n, k, s, t) != b) { ok = false; cout << "FAIL 3332 brute\n"; }
    }
    if (ok) cout << "OK 3332\n";
}
