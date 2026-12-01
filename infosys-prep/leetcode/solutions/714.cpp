// LC 714 Best Time to Buy and Sell Stock with Transaction Fee
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxProfit(vector<int>& prices, int fee) {
        int cash = 0;              // best profit while holding no stock
        int hold = -prices[0];     // best profit while holding one stock
        for (int i = 1; i < (int)prices.size(); i++) {
            int newCash = max(cash, hold + prices[i] - fee);   // sell today (pay fee)
            int newHold = max(hold, cash - prices[i]);         // buy today
            cash = newCash;
            hold = newHold;
        }
        return cash;
    }
};
// ---- tests ----
int brute(const vector<int>& p, int fee, int i, bool h) {
    if (i == (int)p.size()) return 0;
    int r = brute(p, fee, i + 1, h);
    if (h) r = max(r, p[i] - fee + brute(p, fee, i + 1, false));
    else r = max(r, -p[i] + brute(p, fee, i + 1, true));
    return r;
}
int main() {
    bool ok = true;
    { vector<int> a{1,3,2,8,4,9}; ok &= Solution().maxProfit(a, 2) == 8; }
    { vector<int> a{1,3,7,5,10,3}; ok &= Solution().maxProfit(a, 3) == 6; }
    mt19937 rng(714);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 10; vector<int> a(n); for (auto &x : a) x = 1 + rng() % 15; int fee = rng() % 5;
        int exp = brute(a, fee, 0, false); if (Solution().maxProfit(a, fee) != exp) ok = false;
    }
    cout << (ok ? "OK 714" : "FAIL 714") << "\n";
}
