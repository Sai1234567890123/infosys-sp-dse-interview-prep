// LC 1406 Stone Game III
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string stoneGameIII(vector<int>& stoneValue) {
        int n = stoneValue.size();
        // dp[i] = (current player's score - opponent's score) when stones i.. remain
        vector<int> dp(n + 4, 0);
        for (int i = n - 1; i >= 0; i--) {
            dp[i] = INT_MIN;
            int take = 0;
            for (int j = 0; j < 3 && i + j < n; j++) {
                take += stoneValue[i + j];
                dp[i] = max(dp[i], take - dp[i + j + 1]);   // opponent then plays from i+j+1
            }
        }
        return dp[0] > 0 ? "Alice" : dp[0] < 0 ? "Bob" : "Tie";
    }
};
// ---- tests ----
pair<int,int> play(vector<int>& v, int i) {   // returns (mover score, other score), plain minimax
    if (i == (int)v.size()) return {0, 0};
    pair<int,int> best = {INT_MIN, 0}; int take = 0;
    for (int j = 0; j < 3 && i + j < (int)v.size(); j++) {
        take += v[i + j]; auto r = play(v, i + j + 1);
        pair<int,int> cand = {take + r.second, r.first};
        if (cand.first - cand.second > best.first - best.second || best.first == INT_MIN) best = cand;
    }
    return best;
}
int main() {
    Solution sol; bool ok = true;
    vector<int> a = {1,2,3,7}, b = {1,2,3,-9}, c = {1,2,3,6};
    ok &= sol.stoneGameIII(a) == "Bob";
    ok &= sol.stoneGameIII(b) == "Alice";
    ok &= sol.stoneGameIII(c) == "Tie";
    mt19937 rng(1406);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 10 + 1; vector<int> v(n); for (int& x : v) x = (int)(rng() % 11) - 5;
        auto r = play(v, 0); string e = r.first > r.second ? "Alice" : r.first < r.second ? "Bob" : "Tie";
        if (sol.stoneGameIII(v) != e) ok = false;
    }
    puts(ok ? "OK 1406" : "FAIL 1406");
}
