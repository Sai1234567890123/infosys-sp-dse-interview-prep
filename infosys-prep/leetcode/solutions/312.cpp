// LC 312 Burst Balloons
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxCoins(vector<int>& nums) {
        vector<int> a = {1};
        a.insert(a.end(), nums.begin(), nums.end());
        a.push_back(1);                       // pad with virtual 1s at both ends
        int m = a.size();
        // dp[l][r] = best coins from bursting everything strictly between l and r
        vector<vector<int>> dp(m, vector<int>(m, 0));
        for (int len = 2; len < m; len++)
            for (int l = 0; l + len < m; l++) {
                int r = l + len;
                for (int k = l + 1; k < r; k++)   // k is the LAST balloon burst in (l, r)
                    dp[l][r] = max(dp[l][r], dp[l][k] + a[l] * a[k] * a[r] + dp[k][r]);
            }
        return dp[0][m - 1];
    }
};
// ---- tests ----
int brute(vector<int> v) {
    if (v.empty()) return 0;
    int best = 0;
    for (size_t i = 0; i < v.size(); i++) {
        int l = i ? v[i - 1] : 1, r = i + 1 < v.size() ? v[i + 1] : 1;
        vector<int> w = v; w.erase(w.begin() + i);
        best = max(best, l * v[i] * r + brute(w));
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{3,1,5,8}; if (Solution().maxCoins(a) != 167) { ok = false; cout << "FAIL 312 ex1\n"; } }
    { vector<int> a{1,5}; if (Solution().maxCoins(a) != 10) { ok = false; cout << "FAIL 312 ex2\n"; } }
    mt19937 rng(5);
    for (int t = 0; t < 300; t++) {
        int n = rng() % 6 + 1; vector<int> a(n); for (auto& x : a) x = rng() % 10;
        if (Solution().maxCoins(a) != brute(a)) { ok = false; cout << "FAIL 312 brute\n"; break; }
    }
    if (ok) cout << "OK 312\n";
}
