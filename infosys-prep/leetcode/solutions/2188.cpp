// LC 2188 Minimum Time to Finish the Race
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumFinishTime(vector<vector<int>>& tires, int changeTime, int numLaps) {
        const long long INF = LLONG_MAX / 4;
        // best[x] = fastest time to drive x laps in a row on one tire (no change)
        vector<long long> best(numLaps + 1, INF);
        for (auto& t : tires) {
            long long f = t[0], r = t[1], lap = f, total = 0;
            for (int x = 1; x <= numLaps; x++) {
                total += lap;
                best[x] = min(best[x], total);
                // once a lap costs at least changeTime + f, a fresh tire is never worse: stop (x stays ~ < 20)
                if (lap >= changeTime + f) break;
                lap *= r;
            }
        }
        // dp[i] = min time for i laps; every stint after the first pays changeTime
        vector<long long> dp(numLaps + 1, INF);
        dp[0] = -changeTime;   // so the first stint pays no change
        for (int i = 1; i <= numLaps; i++)
            for (int x = 1; x <= i; x++) {
                if (best[x] >= INF) break;   // longer stints are never useful once one is unavailable
                dp[i] = min(dp[i], dp[i - x] + changeTime + best[x]);
            }
        return (int)dp[numLaps];
    }
};
// ---- tests ----
long long brute(const vector<vector<int>>& tires, int ch, int laps) {
    vector<long long> dp(laps + 1, LLONG_MAX / 4); dp[0] = -ch;
    for (int i = 1; i <= laps; i++)
        for (auto& t : tires) { long long lap = t[0], tot = 0; for (int x = 1; x <= i; x++) { tot += lap; lap *= t[1]; dp[i] = min(dp[i], dp[i - x] + ch + tot); } }
    return dp[laps];
}
int main() {
    bool ok = true;
    { vector<vector<int>> t{{2,3},{3,4}}; ok &= Solution().minimumFinishTime(t, 5, 4) == 21; }
    { vector<vector<int>> t{{1,10},{2,2},{3,4}}; ok &= Solution().minimumFinishTime(t, 6, 5) == 25; }
    if (!ok) { cout << "FAIL 2188 examples\n"; return 0; }
    mt19937 rng(103);
    for (int it = 0; it < 500; it++) {
        int T = 1 + rng() % 3; vector<vector<int>> t(T); for (auto& x : t) x = {1 + (int)(rng() % 10), 2 + (int)(rng() % 4)};
        int ch = 1 + rng() % 20, laps = 1 + rng() % 12;
        if (Solution().minimumFinishTime(t, ch, laps) != brute(t, ch, laps)) { ok = false; break; }
    }
    { vector<vector<int>> t(100000, vector<int>{100000, 100000}); int r = Solution().minimumFinishTime(t, 100000, 1000); ok &= r == 100000 * 1000 + 100000 * 999; }
    cout << (ok ? "OK 2188" : "FAIL 2188 brute") << "\n";
}
