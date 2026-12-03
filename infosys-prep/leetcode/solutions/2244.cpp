// LC 2244 Minimum Rounds to Complete All Tasks
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumRounds(vector<int>& tasks) {
        unordered_map<int, int> cnt;
        for (int t : tasks) cnt[t]++;
        int rounds = 0;
        for (auto& [level, c] : cnt) {
            if (c == 1) return -1;      // a single task can never be finished
            rounds += (c + 2) / 3;      // ceil(c/3): use 3s, fix the remainder with 2s
        }
        return rounds;
    }
};
// ---- tests ----
int brute(vector<int> t) {
    map<int,int> cnt; for (int x : t) cnt[x]++;
    int res = 0;
    for (auto& [k, c] : cnt) {
        vector<int> dp(c + 1, 1e9); dp[0] = 0;
        for (int i = 2; i <= c; i++) { dp[i] = min(dp[i], dp[i-2] + 1); if (i >= 3) dp[i] = min(dp[i], dp[i-3] + 1); }
        if (dp[c] >= 1e9) return -1;
        res += dp[c];
    }
    return res;
}
int main() {
    bool ok = true;
    vector<pair<vector<int>, int>> ex = {{{2,2,3,3,2,4,4,4,4,4}, 4}, {{2,3,3}, -1}};
    for (auto& [v, e] : ex) { int r = Solution().minimumRounds(v); if (r != e) { ok = false; printf("FAIL 2244 example got %d want %d\n", r, e); } }
    mt19937 rng(1);
    for (int it = 0; it < 500; it++) {
        int n = rng() % 20 + 1; vector<int> v(n); for (auto& x : v) x = rng() % 4 + 1;
        int r = Solution().minimumRounds(v), b = brute(v);
        if (r != b) { ok = false; printf("FAIL 2244 brute got %d want %d\n", r, b); break; }
    }
    if (ok) printf("OK 2244\n");
}
