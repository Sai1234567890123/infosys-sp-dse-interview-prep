// LC 354 Russian Doll Envelopes
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxEnvelopes(vector<vector<int>>& envelopes) {
        // width ascending; for equal width, height DESCENDING so two of the same width
        // can never both be in the increasing sequence
        sort(envelopes.begin(), envelopes.end(), [](const vector<int>& a, const vector<int>& b) {
            return a[0] != b[0] ? a[0] < b[0] : a[1] > b[1];
        });
        vector<int> tails;   // tails[len-1] = smallest ending height of a chain of length len
        for (auto& e : envelopes) {
            auto it = lower_bound(tails.begin(), tails.end(), e[1]);   // strictly increasing LIS
            if (it == tails.end()) tails.push_back(e[1]);
            else *it = e[1];
        }
        return tails.size();
    }
};
// ---- tests ----
int brute(vector<vector<int>> e) {
    sort(e.begin(), e.end()); int n = e.size(), best = 0; vector<int> dp(n, 1);
    for (int i = 0; i < n; i++) { for (int j = 0; j < i; j++) if (e[j][0] < e[i][0] && e[j][1] < e[i][1]) dp[i] = max(dp[i], dp[j]+1); best = max(best, dp[i]); }
    return best;
}
int main() {
    bool ok = true;
    vector<pair<vector<vector<int>>,int>> ex = {{{{5,4},{6,4},{6,7},{2,3}},3},{{{1,1},{1,1},{1,1}},1}};
    for (auto& [v, e] : ex) if (Solution().maxEnvelopes(v) != e) { ok = false; printf("FAIL 354 example\n"); }
    mt19937 rng(18);
    for (int it = 0; it < 500; it++) {
        vector<vector<int>> v(rng()%10+1); for (auto& x : v) x = {(int)(rng()%6+1), (int)(rng()%6+1)};
        auto c = v;
        if (Solution().maxEnvelopes(c) != brute(v)) { ok = false; printf("FAIL 354 brute\n"); break; }
    }
    if (ok) printf("OK 354\n");
}
