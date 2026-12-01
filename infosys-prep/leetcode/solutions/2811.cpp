// LC 2811 Check if it is Possible to Split Array
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool canSplitArray(vector<int>& nums, int m) {
        int n = nums.size();
        if (n <= 2) return true;                 // splitting into singles is always allowed
        // some adjacent pair with sum >= m can be kept as the last "good" block while
        // we peel single elements off the ends one by one
        for (int i = 0; i + 1 < n; i++)
            if (nums[i] + nums[i + 1] >= m) return true;
        return false;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](vector<int> v, int m, bool exp) { bool r = Solution().canSplitArray(v, m); if (r != exp) { ok = false; printf("FAIL 2811 got %d exp %d\n", r, exp); } };
    chk({2,2,1}, 4, true); chk({2,1,3}, 5, false); chk({2,3,3,2,3}, 6, true);
    mt19937 rng(7);
    for (int t = 0; t < 400; t++) {   // brute: interval DP can[l][r]
        int n = rng() % 7 + 1, m = rng() % 12 + 1; vector<int> v(n); for (auto &x : v) x = rng() % 6 + 1;
        vector<int> pre(n + 1, 0); for (int i = 0; i < n; i++) pre[i + 1] = pre[i] + v[i];
        vector<vector<char>> can(n, vector<char>(n, 0));
        for (int i = 0; i < n; i++) can[i][i] = 1;
        for (int len = 2; len <= n; len++) for (int l = 0; l + len - 1 < n; l++) { int r = l + len - 1;
            for (int k = l; k < r; k++) { bool g1 = (k == l) || pre[k + 1] - pre[l] >= m, g2 = (k + 1 == r) || pre[r + 1] - pre[k + 1] >= m;
                if (g1 && g2 && can[l][k] && can[k + 1][r]) can[l][r] = 1; } }
        chk(v, m, can[0][n - 1]);
    }
    if (ok) puts("OK 2811");
}
