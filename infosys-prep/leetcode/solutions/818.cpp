// LC 818 Race Car
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int racecar(int target) {
        // dp[t] = shortest instruction count to reach t from 0 with speed +1
        vector<int> dp(target + 1, INT_MAX);
        dp[0] = 0;
        for (int t = 1; t <= target; t++) {
            int n = 32 - __builtin_clz(t);            // n A's reach 2^n - 1 >= t (first time)
            if (t == (1 << n) - 1) { dp[t] = n; continue; }
            // 1) go past: n A's to 2^n - 1, R, then solve the remaining distance backwards
            dp[t] = n + 1 + dp[(1 << n) - 1 - t];
            // 2) stop short: n-1 A's to 2^(n-1) - 1, R, m A's back, R, then solve the rest forwards
            for (int m = 0; m < n - 1; m++) {
                int pos = (1 << (n - 1)) - (1 << m);  // position after going back 2^m - 1
                dp[t] = min(dp[t], (n - 1) + 1 + m + 1 + dp[t - pos]);
            }
        }
        return dp[target];
    }
};
// ---- tests ----
int bfs(int target) {                             // brute: BFS over (position, speed) with generous bounds
    int lim = 4 * target + 8; set<pair<int,int>> seen; queue<tuple<int,int,int>> q; q.push({0, 1, 0}); seen.insert({0, 1});
    while (!q.empty()) {
        auto [p, s, d] = q.front(); q.pop();
        if (p == target) return d;
        pair<int,int> nx[2] = {{p + s, 2 * s}, {p, s > 0 ? -1 : 1}};
        for (auto& st : nx) if (abs(st.first) <= lim && abs(st.second) <= 2 * lim && seen.insert(st).second) q.push({st.first, st.second, d + 1});
    }
    return -1;
}
int main() {
    bool ok = true;
    ok &= Solution().racecar(3) == 2;
    ok &= Solution().racecar(6) == 5;
    for (int t = 1; t <= 300 && ok; t++) if (Solution().racecar(t) != bfs(t)) ok = false;
    ok &= Solution().racecar(10000) == bfs(10000);
    cout << (ok ? "OK 818" : "FAIL 818") << "\n";
}
