// LC 2412 Minimum Money Required Before Transactions
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long minimumMoney(vector<vector<int>>& transactions) {
        long long totalLoss = 0;   // money lost by all losing transactions (cost > cashback)
        long long extra = 0;       // worst amount still needed for the transaction done last
        for (auto& t : transactions) {
            long long cost = t[0], back = t[1];
            totalLoss += max(0LL, cost - back);
            // Worst order: all other losers first. Then for a loser we still need its cashback on
            // top of the remaining loss (loss + back = cost); for a non-loser we need its cost.
            extra = max(extra, min(cost, back));
        }
        return totalLoss + extra;
    }
};
// ---- tests ----
long long brute(vector<vector<int>> t) {
    int n = t.size(); vector<int> p(n); iota(p.begin(), p.end(), 0); long long worst = 0;
    do {
        long long need = 0, cur = 0;   // cur = net change so far
        for (int i : p) { need = max(need, t[i][0] - cur); cur += t[i][1] - t[i][0]; }
        worst = max(worst, need);
    } while (next_permutation(p.begin(), p.end()));
    return worst;
}
int main() {
    bool ok = true;
    { vector<vector<int>> t{{2,1},{5,0},{4,2}}; ok &= Solution().minimumMoney(t) == 10; }
    { vector<vector<int>> t{{3,0},{0,3}}; ok &= Solution().minimumMoney(t) == 3; }
    mt19937 rng(107);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 6; vector<vector<int>> t(n);
        for (auto &v : t) v = {(int)(rng() % 10), (int)(rng() % 10)};
        if (Solution().minimumMoney(t) != brute(t)) ok = false;
    }
    cout << (ok ? "OK 2412" : "FAIL 2412") << "\n";
}
