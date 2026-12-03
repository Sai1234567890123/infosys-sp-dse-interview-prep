// LC 2826 Sorting Three Groups
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumOperations(vector<int>& nums) {
        // keep the longest non-decreasing subsequence; dp[v] = its best length ending with value v
        int dp[4] = {0, 0, 0, 0};
        for (int x : nums) {
            int best = 0;
            for (int v = 1; v <= x; v++) best = max(best, dp[v]);   // can follow any value <= x
            dp[x] = best + 1;
        }
        return (int)nums.size() - max({dp[1], dp[2], dp[3]});      // remove everything else
    }
};
// ---- tests ----
int brute(vector<int>& a) {
    int n = a.size(), best = n;
    for (int m = 0; m < (1 << n); m++) {      // m = set of removed indices
        int prev = 0; bool ok = true;
        for (int i = 0; i < n; i++) if (!(m >> i & 1)) { if (a[i] < prev) { ok = false; break; } prev = a[i]; }
        if (ok) best = min(best, __builtin_popcount(m));
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{2,1,3,2,1}; ok &= Solution().minimumOperations(a) == 3; }
    { vector<int> a{1,3,2,1,3,3}; ok &= Solution().minimumOperations(a) == 2; }
    { vector<int> a{2,2,2,2,3,3}; ok &= Solution().minimumOperations(a) == 0; }
    mt19937 rng(113);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 12; vector<int> a(n); for (auto& x : a) x = 1 + rng() % 3;
        if (Solution().minimumOperations(a) != brute(a)) ok = false;
    }
    cout << (ok ? "OK 2826" : "FAIL 2826") << "\n";
}
