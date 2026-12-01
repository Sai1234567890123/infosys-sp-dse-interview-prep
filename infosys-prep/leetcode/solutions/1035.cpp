// LC 1035 Uncrossed Lines
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxUncrossedLines(vector<int>& nums1, vector<int>& nums2) {
        // non-crossing equal-value lines = a common subsequence, so this is LCS
        int n = nums1.size(), m = nums2.size();
        vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));
        for (int i = 1; i <= n; i++)
            for (int j = 1; j <= m; j++)
                dp[i][j] = (nums1[i-1] == nums2[j-1]) ? dp[i-1][j-1] + 1        // connect them
                                                     : max(dp[i-1][j], dp[i][j-1]); // skip one
        return dp[n][m];
    }
};
// ---- tests ----
int brute(vector<int>& a, vector<int>& b, int i, int j) {
    if (i == (int)a.size() || j == (int)b.size()) return 0;
    int best = max(brute(a, b, i+1, j), brute(a, b, i, j+1));
    for (int k = j; k < (int)b.size(); k++) if (a[i] == b[k]) best = max(best, 1 + brute(a, b, i+1, k+1));
    return best;
}
int main() {
    bool ok = true;
    vector<tuple<vector<int>,vector<int>,int>> ex = {{{1,4,2},{1,2,4},2},{{2,5,1,2,5},{10,5,2,1,5,2},3},{{1,3,7,1,7,5},{1,9,2,5,1},2}};
    for (auto& [a, b, e] : ex) if (Solution().maxUncrossedLines(a, b) != e) { ok = false; printf("FAIL 1035 example\n"); }
    mt19937 rng(5);
    for (int it = 0; it < 300; it++) {
        vector<int> a(rng()%7+1), b(rng()%7+1); for (auto& x : a) x = rng()%3+1; for (auto& x : b) x = rng()%3+1;
        if (Solution().maxUncrossedLines(a, b) != brute(a, b, 0, 0)) { ok = false; printf("FAIL 1035 brute\n"); break; }
    }
    if (ok) printf("OK 1035\n");
}
