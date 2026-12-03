// LC 1713 Minimum Operations to Make a Subsequence
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minOperations(vector<int>& target, vector<int>& arr) {
        unordered_map<int, int> pos;                     // target values are distinct: value -> index
        for (int i = 0; i < (int)target.size(); i++) pos[target[i]] = i;
        // elements of arr we keep must appear in target order -> LIS of their target indices
        vector<int> tails;                               // tails[L] = smallest end of an increasing run of length L+1
        for (int x : arr) {
            auto it = pos.find(x);
            if (it == pos.end()) continue;               // value not in target: useless
            int v = it->second;
            auto p = lower_bound(tails.begin(), tails.end(), v);   // strictly increasing
            if (p == tails.end()) tails.push_back(v); else *p = v;
        }
        return target.size() - tails.size();             // insert every target element not already matched
    }
};
// ---- tests ----
int brute(vector<int> t, vector<int> a) {   // LCS DP
    int n = t.size(), m = a.size(); vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));
    for (int i = 1; i <= n; i++) for (int j = 1; j <= m; j++) dp[i][j] = t[i-1] == a[j-1] ? dp[i-1][j-1] + 1 : max(dp[i-1][j], dp[i][j-1]);
    return n - dp[n][m];
}
int main() {
    bool ok = true;
    { vector<int> t{5,1,3}, a{9,4,2,3,4}; ok &= Solution().minOperations(t, a) == 2; }
    { vector<int> t{6,4,8,1,3,2}, a{4,7,6,2,3,8,6,1}; ok &= Solution().minOperations(t, a) == 3; }
    mt19937 rng(35);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 8, m = 1 + rng() % 12; vector<int> p(12); iota(p.begin(), p.end(), 1); shuffle(p.begin(), p.end(), rng);
        vector<int> t(p.begin(), p.begin() + n), a(m); for (auto& x : a) x = 1 + rng() % 12;
        if (Solution().minOperations(t, a) != brute(t, a)) ok = false;
    }
    cout << (ok ? "OK 1713" : "FAIL 1713") << "\n";
}
