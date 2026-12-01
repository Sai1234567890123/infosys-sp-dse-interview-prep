// LC 1986 Minimum Number of Work Sessions to Finish the Tasks
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minSessions(vector<int>& tasks, int sessionTime) {
        int n = tasks.size(), N = 1 << n;
        // dp[mask] = {sessions used, time used in the last (open) session}, minimized lexicographically
        vector<pair<int, int>> dp(N, {INT_MAX, INT_MAX});
        dp[0] = {1, 0};
        for (int mask = 0; mask < N; mask++) {
            if (dp[mask].first == INT_MAX) continue;
            for (int i = 0; i < n; i++) {
                if (mask >> i & 1) continue;
                auto [s, t] = dp[mask];
                pair<int, int> nxt = (t + tasks[i] <= sessionTime) ? make_pair(s, t + tasks[i])  // fits in open session
                                                                   : make_pair(s + 1, tasks[i]);  // start a new one
                dp[mask | 1 << i] = min(dp[mask | 1 << i], nxt);
            }
        }
        return dp[N - 1].first;
    }
};
// ---- tests ----
int best;
void bt(vector<int>& t, int i, vector<int>& bins, int cap) {
    if ((int)bins.size() >= best) return;
    if (i == (int)t.size()) { best = bins.size(); return; }
    for (size_t j = 0; j < bins.size(); j++) if (bins[j] + t[i] <= cap) { bins[j] += t[i]; bt(t, i + 1, bins, cap); bins[j] -= t[i]; }
    bins.push_back(t[i]); bt(t, i + 1, bins, cap); bins.pop_back();
}
int main() {
    bool ok = true;
    vector<int> a = {1,2,3}, b = {3,1,3,1,1}, c = {1,2,3,4,5};
    if (Solution().minSessions(a, 3) != 2) { ok = false; cout << "FAIL 1986 ex1\n"; }
    if (Solution().minSessions(b, 8) != 2) { ok = false; cout << "FAIL 1986 ex2\n"; }
    if (Solution().minSessions(c, 15) != 1) { ok = false; cout << "FAIL 1986 ex3\n"; }
    mt19937 rng(14);
    for (int t = 0; t < 400 && ok; t++) {
        int n = rng() % 9 + 1; vector<int> v(n); for (auto& x : v) x = rng() % 10 + 1;
        int cap = *max_element(v.begin(), v.end()) + rng() % (16 - *max_element(v.begin(), v.end()));
        best = INT_MAX; vector<int> bins; bt(v, 0, bins, cap);
        if (best != Solution().minSessions(v, cap)) { ok = false; cout << "FAIL 1986 brute\n"; }
    }
    if (ok) cout << "OK 1986\n";
}
