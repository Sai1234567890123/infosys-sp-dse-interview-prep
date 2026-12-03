// LC 300 Longest Increasing Subsequence
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int lengthOfLIS(vector<int>& nums) {
        // tails[L-1] = smallest possible last value of an increasing subsequence of length L
        vector<int> tails;
        for (int x : nums) {
            auto it = lower_bound(tails.begin(), tails.end(), x);   // first tail >= x
            if (it == tails.end()) tails.push_back(x);   // x extends the longest one
            else *it = x;                                // x gives a smaller tail for that length
        }
        return tails.size();
    }
};
// ---- tests ----
int brute(vector<int>& a) {
    int n = a.size(), best = 0; vector<int> dp(n, 1);
    for (int i = 0; i < n; i++) { for (int j = 0; j < i; j++) if (a[j] < a[i]) dp[i] = max(dp[i], dp[j]+1); best = max(best, dp[i]); }
    return best;
}
int main() {
    bool ok = true;
    vector<pair<vector<int>,int>> ex = {{{10,9,2,5,3,7,101,18},4},{{0,1,0,3,2,3},4},{{7,7,7,7,7,7,7},1}};
    for (auto& [v, e] : ex) if (Solution().lengthOfLIS(v) != e) { ok = false; printf("FAIL 300 example\n"); }
    mt19937 rng(31);
    for (int it = 0; it < 500; it++) {
        vector<int> v(rng()%15+1); for (auto& x : v) x = (int)(rng()%11)-5;
        if (Solution().lengthOfLIS(v) != brute(v)) { ok = false; printf("FAIL 300 brute\n"); break; }
    }
    if (ok) printf("OK 300\n");
}
