// LC 1690 Stone Game VII
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int stoneGameVII(vector<int>& stones) {
        int n = stones.size();
        vector<int> pre(n + 1, 0);
        for (int i = 0; i < n; i++) pre[i + 1] = pre[i] + stones[i];
        // dp[i][j] = best (current player - other player) on stones[i..j]
        vector<vector<int>> dp(n, vector<int>(n, 0));
        for (int i = n - 2; i >= 0; i--)
            for (int j = i + 1; j < n; j++) {
                int takeLeft = (pre[j + 1] - pre[i + 1]) - dp[i + 1][j];  // score = sum of i+1..j
                int takeRight = (pre[j] - pre[i]) - dp[i][j - 1];         // score = sum of i..j-1
                dp[i][j] = max(takeLeft, takeRight);
            }
        return dp[0][n - 1];
    }
};
// ---- tests ----
int brute(vector<int>& a, int i, int j) {
    if (i == j) return 0;
    int s = 0; for (int t = i; t <= j; t++) s += a[t];
    return max(s - a[i] - brute(a, i + 1, j), s - a[j] - brute(a, i, j - 1));
}
int main() {
    bool ok = true;
    auto chk = [&](vector<int> a, int e) { if (Solution().stoneGameVII(a) != e) ok = false, cout << "FAIL 1690 ex\n"; };
    chk({5,3,1,4,2}, 6); chk({7,90,5,1,100,10,10,2}, 122);
    mt19937 rng(25);
    for (int t = 0; t < 300; t++) {
        int n = rng()%10+2; vector<int> a(n); for (auto& x : a) x = rng()%20+1;
        if (Solution().stoneGameVII(a) != brute(a, 0, n - 1)) { ok = false; cout << "FAIL 1690 brute\n"; break; }
    }
    if (ok) cout << "OK 1690\n";
}
