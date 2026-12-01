// LC 322 Coin Change
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int coinChange(vector<int>& coins, int amount) {
        const int INF = INT_MAX / 2;
        vector<int> dp(amount + 1, INF);               // dp[a] = fewest coins to make a
        dp[0] = 0;
        for (int a = 1; a <= amount; a++)
            for (int c : coins)
                if (c <= a && dp[a - c] + 1 < dp[a]) dp[a] = dp[a - c] + 1; // last coin is c
        return dp[amount] >= INF ? -1 : dp[amount];
    }
};
// ---- tests ----
int brute(vector<int>& c, int a, int i) {     // try every count of coin i
    if (a == 0) return 0;
    if (i == (int)c.size()) return INT_MAX / 2;
    int best = INT_MAX / 2;
    for (int k = 0; (long long)k * c[i] <= a; k++) best = min(best, k + brute(c, a - k * c[i], i + 1));
    return best;
}
int main() {
    bool ok = true;
    auto chk = [&](vector<int> c, int a, int e) { if (Solution().coinChange(c, a) != e) ok = false, cout << "FAIL 322 ex\n"; };
    chk({1,2,5}, 11, 3); chk({2}, 3, -1); chk({1}, 0, 0);
    mt19937 rng(27);
    for (int t = 0; t < 300; t++) {
        int m = rng()%4+1, a = rng()%30; vector<int> c(m); for (auto& x : c) x = rng()%12+1;
        int b = brute(c, a, 0); if (b >= INT_MAX / 2) b = -1;
        if (Solution().coinChange(c, a) != b) { ok = false; cout << "FAIL 322 brute\n"; break; }
    }
    if (ok) cout << "OK 322\n";
}
