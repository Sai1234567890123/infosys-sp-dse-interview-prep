// LC 1218 Longest Arithmetic Subsequence of Given Difference
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int longestSubsequence(vector<int>& arr, int difference) {
        unordered_map<int, int> best;   // best[v] = longest valid subsequence ending with value v
        int ans = 0;
        for (int x : arr) {
            // extend the best chain ending at x - difference (0 if none seen yet)
            auto it = best.find(x - difference);
            int len = (it == best.end() ? 0 : it->second) + 1;
            best[x] = len;              // later x overrides: it can only be as good or better
            ans = max(ans, len);
        }
        return ans;
    }
};
// ---- tests ----
int brute(vector<int>& a, int d) {
    int n = a.size(), ans = 0; vector<int> dp(n, 1);
    for (int i = 0; i < n; i++) { for (int j = 0; j < i; j++) if (a[i] - a[j] == d) dp[i] = max(dp[i], dp[j] + 1); ans = max(ans, dp[i]); }
    return ans;
}
int main() {
    bool ok = true;
    vector<tuple<vector<int>,int,int>> ex = {{{1,2,3,4},1,4},{{1,3,5,7},1,1},{{1,5,7,8,5,3,4,2,1},-2,4}};
    for (auto& [v, d, e] : ex) if (Solution().longestSubsequence(v, d) != e) { ok = false; printf("FAIL 1218 example\n"); }
    mt19937 rng(13);
    for (int it = 0; it < 500; it++) {
        vector<int> v(rng()%12+1); for (auto& x : v) x = (int)(rng()%11) - 5; int d = (int)(rng()%5) - 2;
        if (Solution().longestSubsequence(v, d) != brute(v, d)) { ok = false; printf("FAIL 1218 brute\n"); break; }
    }
    if (ok) printf("OK 1218\n");
}
