// LC 1335 Minimum Difficulty of a Job Schedule
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minDifficulty(vector<int>& jobDifficulty, int d) {
        int n = jobDifficulty.size();
        if (n < d) return -1;                       // each day needs at least one job
        const int INF = 1e9;
        // dp[i] = min difficulty to finish the first i jobs in the current number of days
        vector<int> dp(n + 1, INF);
        dp[0] = 0;
        for (int day = 1; day <= d; day++) {
            vector<int> nd(n + 1, INF);
            for (int i = day; i <= n; i++) {        // jobs 0..i-1 done after `day` days
                int mx = 0;
                for (int j = i - 1; j >= day - 1; j--) { // today does jobs j..i-1
                    mx = max(mx, jobDifficulty[j]);
                    if (dp[j] < INF) nd[i] = min(nd[i], dp[j] + mx);
                }
            }
            dp = nd;
        }
        return dp[n];
    }
};
// ---- tests ----
int brute(const vector<int>& a, int start, int d) {
    int n = a.size();
    if (d == 0) return start == n ? 0 : 1e9;
    if (start == n) return 1e9;
    int best = 1e9, mx = 0;
    for (int e = start; e < n; e++) { mx = max(mx, a[e]); best = min(best, mx + brute(a, e + 1, d - 1)); }
    return best;
}
int main() {
    bool ok = true;
    vector<pair<pair<vector<int>, int>, int>> ex = {{{{6,5,4,3,2,1},2},7},{{{9,9,9},4},-1},{{{1,1,1},3},3}};
    for (auto& e : ex) { auto v = e.first.first; if (Solution().minDifficulty(v, e.first.second) != e.second) { ok = false; cout << "FAIL 1335 example\n"; } }
    mt19937 rng(1);
    for (int t = 0; t < 400; t++) {
        int n = rng() % 8 + 1, d = rng() % 9 + 1; vector<int> a(n); for (auto& x : a) x = rng() % 20;
        int b = brute(a, 0, d); if (b >= 1e9) b = -1;
        if (Solution().minDifficulty(a, d) != b) { ok = false; cout << "FAIL 1335 brute\n"; break; }
    }
    if (ok) cout << "OK 1335\n";
}
