// LC 983 Minimum Cost For Tickets
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int mincostTickets(vector<int>& days, vector<int>& costs) {
        int last = days.back();
        vector<bool> travel(last + 1, false);
        for (int d : days) travel[d] = true;
        vector<int> dp(last + 1, 0);   // dp[d] = min cost to cover all travel days <= d
        for (int d = 1; d <= last; d++) {
            if (!travel[d]) { dp[d] = dp[d - 1]; continue; }   // no travel: nothing to buy
            // the pass covering day d was bought for a window ending at d
            dp[d] = min({dp[d - 1] + costs[0],
                         dp[max(0, d - 7)] + costs[1],
                         dp[max(0, d - 30)] + costs[2]});
        }
        return dp[last];
    }
};
// ---- tests ----
// brute: at the first uncovered travel day, try buying each pass starting that day
int bruteRec(vector<int>& days, vector<int>& costs, int i) {
    if (i == (int)days.size()) return 0;
    int best = INT_MAX, len[3] = {1, 7, 30};
    for (int p = 0; p < 3; p++) {
        int j = i; while (j < (int)days.size() && days[j] < days[i] + len[p]) j++;
        best = min(best, costs[p] + bruteRec(days, costs, j));
    }
    return best;
}
int main() {
    bool ok = true;
    vector<tuple<vector<int>,vector<int>,int>> ex = {{{1,4,6,7,8,20},{2,7,15},11},{{1,2,3,4,5,6,7,8,9,10,30,31},{2,7,15},17}};
    for (auto& [d, c, e] : ex) if (Solution().mincostTickets(d, c) != e) { ok = false; printf("FAIL 983 example\n"); }
    mt19937 rng(4);
    for (int it = 0; it < 400; it++) {
        set<int> s; int n = rng() % 12 + 1; while ((int)s.size() < n) s.insert(rng() % 80 + 1);
        vector<int> d(s.begin(), s.end()), c = {(int)(rng()%10+1), (int)(rng()%30+1), (int)(rng()%60+1)};
        if (Solution().mincostTickets(d, c) != bruteRec(d, c, 0)) { ok = false; printf("FAIL 983 brute\n"); break; }
    }
    if (ok) printf("OK 983\n");
}
