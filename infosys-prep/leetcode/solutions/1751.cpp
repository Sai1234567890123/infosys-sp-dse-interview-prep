// LC 1751 Maximum Number of Events That Can Be Attended II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxValue(vector<vector<int>>& events, int k) {
        int n = events.size();
        sort(events.begin(), events.end());                  // by start day
        vector<int> starts(n), nxt(n);
        for (int i = 0; i < n; i++) starts[i] = events[i][0];
        for (int i = 0; i < n; i++)                          // first event starting after i ends
            nxt[i] = upper_bound(starts.begin(), starts.end(), events[i][1]) - starts.begin();
        // dp[j][i] = best value using events i..n-1 with at most j picks
        vector<vector<int>> dp(k + 1, vector<int>(n + 1, 0));
        for (int j = 1; j <= k; j++)
            for (int i = n - 1; i >= 0; i--)
                dp[j][i] = max(dp[j][i + 1],                          // skip event i
                               events[i][2] + dp[j - 1][nxt[i]]);     // take it, jump past its end
        return dp[k][0];
    }
};
// ---- tests ----
int brute(vector<vector<int>> ev, int k) {
    int n = ev.size(), best = 0;
    for (int m = 0; m < (1 << n); m++) {
        if (__builtin_popcount(m) > k) continue;
        bool fine = true; int s = 0;
        for (int i = 0; i < n; i++) if (m >> i & 1) { s += ev[i][2];
            for (int j = i + 1; j < n; j++) if (m >> j & 1) if (!(ev[i][1] < ev[j][0] || ev[j][1] < ev[i][0])) fine = false; }
        if (fine) best = max(best, s);
    }
    return best;
}
int main() {
    bool ok = true;
    vector<tuple<vector<vector<int>>, int, int>> ex = {
        {{{1,2,4},{3,4,3},{2,3,1}}, 2, 7}, {{{1,2,4},{3,4,3},{2,3,10}}, 2, 10}, {{{1,1,1},{2,2,2},{3,3,3},{4,4,4}}, 3, 9}};
    for (auto& [ev, k, e] : ex) { Solution s; auto v = ev; if (s.maxValue(v, k) != e) { ok = false; cout << "FAIL 1751 example\n"; } }
    mt19937 rng(1751);
    for (int it = 0; it < 500 && ok; it++) {
        int n = rng() % 10 + 1, k = rng() % n + 1; vector<vector<int>> ev(n);
        for (auto& e : ev) { int a = rng() % 12 + 1, b = a + rng() % 4; e = {a, b, (int)(rng() % 20) + 1}; }
        auto exp = brute(ev, k); Solution s;
        if (s.maxValue(ev, k) != exp) { ok = false; cout << "FAIL 1751 brute\n"; }
    }
    if (ok) cout << "OK 1751\n";
}
