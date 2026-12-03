// LC 122 Best Time to Buy and Sell Stock II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxProfit(vector<int>& prices) {
        int profit = 0;
        for (size_t i = 1; i < prices.size(); i++)
            profit += max(0, prices[i] - prices[i - 1]);   // collect every upward step
        return profit;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](vector<int> v, int exp) { int r = Solution().maxProfit(v); if (r != exp) { ok = false; printf("FAIL 122 got %d exp %d\n", r, exp); } };
    chk({7,1,5,3,6,4}, 7); chk({1,2,3,4,5}, 4); chk({7,6,4,3,1}, 0);
    mt19937 rng(9);
    for (int t = 0; t < 300; t++) {   // brute: hold / not-hold DP
        int n = rng() % 8 + 1; vector<int> v(n); for (auto &x : v) x = rng() % 15;
        long long hold = -1e9, cash = 0; for (int p : v) { long long h = max(hold, cash - p), c = max(cash, hold + p); hold = h; cash = c; }
        chk(v, cash);
    }
    if (ok) puts("OK 122");
}
