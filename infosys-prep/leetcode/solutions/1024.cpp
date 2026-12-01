// LC 1024 Video Stitching
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int videoStitching(vector<vector<int>>& clips, int time) {
        vector<int> reach(time + 1, 0);   // reach[s] = farthest end of a clip starting at s
        for (auto& c : clips) if (c[0] <= time) reach[c[0]] = max(reach[c[0]], c[1]);
        int count = 0, curEnd = 0, farthest = 0;
        for (int t = 0; t < time; t++) {
            farthest = max(farthest, reach[t]);   // best clip that starts at or before t
            if (t == curEnd) {                    // current coverage ends here: must take a new clip
                if (farthest <= t) return -1;     // nothing goes past t: gap
                count++;
                curEnd = farthest;
            }
        }
        return count;
    }
};
// ---- tests ----
int brute(vector<vector<int>> c, int T) {   // dp[t] = min clips covering [0,t]
    vector<int> dp(T + 1, 1e9); dp[0] = 0;
    for (int t = 1; t <= T; t++) for (auto& x : c) if (x[0] < t && t <= x[1]) dp[t] = min(dp[t], dp[x[0]] + 1);
    return dp[T] >= 1e9 ? -1 : dp[T];
}
int main() {
    bool ok = true;
    auto chk = [&](vector<vector<int>> c, int T, int exp) { int r = Solution().videoStitching(c, T); if (r != exp) { ok = false; printf("FAIL 1024 got %d exp %d\n", r, exp); } };
    chk({{0,2},{4,6},{8,10},{1,9},{1,5},{5,9}}, 10, 3); chk({{0,1},{1,2}}, 5, -1);
    chk({{0,1},{6,8},{0,2},{5,6},{0,4},{0,3},{6,7},{1,3},{4,7},{1,4},{2,5},{2,6},{3,4},{4,5},{5,7},{6,9}}, 9, 3);
    mt19937 rng(13);
    for (int t = 0; t < 400; t++) { int m = rng() % 8 + 1, T = rng() % 12 + 1; vector<vector<int>> c; for (int i = 0; i < m; i++) { int a = rng() % 14, b = a + rng() % 6; c.push_back({a, b}); } chk(c, T, brute(c, T)); }
    if (ok) puts("OK 1024");
}
