// LC 188 Best Time to Buy and Sell Stock IV
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxProfit(int k, vector<int>& prices) {
        // buy[j] = best cash while holding a stock in the j-th transaction
        // sell[j] = best cash after completing j transactions
        vector<int> buy(k + 1, INT_MIN / 2), sell(k + 1, 0);
        for (int p : prices)
            for (int j = 1; j <= k; j++) {
                buy[j] = max(buy[j], sell[j - 1] - p);   // open transaction j today
                sell[j] = max(sell[j], buy[j] + p);      // close transaction j today
            }
        return sell[k];
    }
};
// ---- tests ----
int bruteRec(const vector<int>& p, int i, int k, bool hold) {
    if (i == (int)p.size()) return hold ? INT_MIN / 2 : 0;
    int best = bruteRec(p, i + 1, k, hold);
    if (hold) best = max(best, p[i] + bruteRec(p, i + 1, k, false));
    else if (k > 0) best = max(best, -p[i] + bruteRec(p, i + 1, k - 1, true));
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{2,4,1}; if (Solution().maxProfit(2, a) != 2) { ok = false; cout << "FAIL 188 ex1\n"; } }
    { vector<int> a{3,2,6,5,0,3}; if (Solution().maxProfit(2, a) != 7) { ok = false; cout << "FAIL 188 ex2\n"; } }
    mt19937 rng(4);
    for (int t = 0; t < 300; t++) {
        int n = rng() % 10 + 1, k = rng() % 4 + 1; vector<int> a(n); for (auto& x : a) x = rng() % 20;
        if (Solution().maxProfit(k, a) != bruteRec(a, 0, k, false)) { ok = false; cout << "FAIL 188 brute\n"; break; }
    }
    if (ok) cout << "OK 188\n";
}
