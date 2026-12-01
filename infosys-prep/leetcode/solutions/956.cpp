// LC 956 Tallest Billboard
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int tallestBillboard(vector<int>& rods) {
        int S = accumulate(rods.begin(), rods.end(), 0);
        // dp[d] = largest height of the shorter support when taller - shorter == d (-1 = impossible)
        vector<int> dp(S + 1, -1);
        dp[0] = 0;
        for (int r : rods) {
            vector<int> cur = dp;                      // option: skip this rod
            for (int d = 0; d <= S; d++) {
                if (dp[d] < 0) continue;
                // add to the taller side
                if (d + r <= S) cur[d + r] = max(cur[d + r], dp[d]);
                // add to the shorter side: difference becomes |d - r|
                int nd = abs(d - r);
                cur[nd] = max(cur[nd], dp[d] + min(d, r));
            }
            dp = cur;
        }
        return dp[0];
    }
};
// ---- tests ----
int brute(vector<int>& a) {
    int n = a.size(), best = 0, tot = 1; for (int i = 0; i < n; i++) tot *= 3;
    for (int m = 0; m < tot; m++) {
        int t = m, l = 0, r = 0;
        for (int i = 0; i < n; i++, t /= 3) { if (t % 3 == 1) l += a[i]; else if (t % 3 == 2) r += a[i]; }
        if (l == r) best = max(best, l);
    }
    return best;
}
int main() {
    bool ok = true;
    auto chk = [&](vector<int> a, int e) { if (Solution().tallestBillboard(a) != e) ok = false, cout << "FAIL 956 ex\n"; };
    chk({1,2,3,6}, 6); chk({1,2,3,4,5,6}, 10); chk({1,2}, 0);
    mt19937 rng(21);
    for (int t = 0; t < 300; t++) {
        int n = rng()%8+1; vector<int> a(n); for (auto& x : a) x = rng()%10+1;
        if (Solution().tallestBillboard(a) != brute(a)) { ok = false; cout << "FAIL 956 brute\n"; break; }
    }
    if (ok) cout << "OK 956\n";
}
