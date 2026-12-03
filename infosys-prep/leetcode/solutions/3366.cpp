// LC 3366 Minimum Array Sum
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minArraySum(vector<int>& nums, int k, int op1, int op2) {
        const int INF = INT_MAX / 2;
        // dp[a][b] = min sum of the processed prefix using a halvings (op1) and b subtractions (op2)
        vector<vector<int>> dp(op1 + 1, vector<int>(op2 + 1, INF));
        dp[0][0] = 0;
        for (int x : nums) {
            int half = (x + 1) / 2;                       // op1 only: ceil(x / 2)
            int sub = x >= k ? x - k : -1;                // op2 only (needs x >= k)
            int both = INF;                               // both ops on x, best valid order
            if (half >= k) both = half - k;               // halve, then subtract
            if (x >= k) both = min(both, (x - k + 1) / 2); // subtract, then halve
            vector<vector<int>> nd(op1 + 1, vector<int>(op2 + 1, INF));
            for (int a = 0; a <= op1; a++)
                for (int b = 0; b <= op2; b++) {
                    if (dp[a][b] >= INF) continue;
                    int cur = dp[a][b];
                    nd[a][b] = min(nd[a][b], cur + x);                                   // no op
                    if (a < op1) nd[a + 1][b] = min(nd[a + 1][b], cur + half);
                    if (b < op2 && sub >= 0) nd[a][b + 1] = min(nd[a][b + 1], cur + sub);
                    if (a < op1 && b < op2 && both < INF) nd[a + 1][b + 1] = min(nd[a + 1][b + 1], cur + both);
                }
            dp = nd;
        }
        int ans = INF;
        for (auto& row : dp) for (int v : row) ans = min(ans, v);   // using fewer ops is allowed
        return ans;
    }
};
// ---- tests ----
int brute(const vector<int>& a, int k, int op1, int op2) {
    int n = a.size(), best = INT_MAX, total = 1; for (int i = 0; i < n; i++) total *= 5;
    for (int code = 0; code < total; code++) {
        int c = code, u1 = 0, u2 = 0, sum = 0; bool good = true;
        for (int i = 0; i < n && good; i++) {
            int ch = c % 5; c /= 5; int x = a[i];
            if (ch == 1) { x = (x + 1) / 2; u1++; }
            else if (ch == 2) { if (x < k) good = false; else x -= k; u2++; }
            else if (ch == 3) { x = (x + 1) / 2; if (x < k) good = false; else x -= k; u1++; u2++; }
            else if (ch == 4) { if (x < k) good = false; else x -= k; x = (x + 1) / 2; u1++; u2++; }
            sum += x;
        }
        if (good && u1 <= op1 && u2 <= op2) best = min(best, sum);
    }
    return best;
}
int main() {
    bool ok = true;
    auto chk = [&](vector<int> a, int k, int o1, int o2, int exp) {
        int got = Solution().minArraySum(a, k, o1, o2);
        if (got != exp) { ok = false; cout << "FAIL 3366 got " << got << " exp " << exp << "\n"; }
    };
    chk({2,8,3,19,3}, 3, 1, 1, 23); chk({2,4,3}, 3, 2, 1, 3);
    mt19937 rng(101);
    for (int it = 0; it < 400; it++) {
        int n = 1 + rng() % 6, k = rng() % 12; vector<int> a(n);
        for (auto& x : a) x = rng() % 25;
        int o1 = rng() % (n + 1), o2 = rng() % (n + 1);
        chk(a, k, o1, o2, brute(a, k, o1, o2));
    }
    cout << (ok ? "OK 3366" : "FAIL 3366") << "\n";
}
