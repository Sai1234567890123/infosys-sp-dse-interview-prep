// LC 121 Best Time to Buy and Sell Stock
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxProfit(vector<int>& prices) {
        int minPrice = INT_MAX, best = 0;
        for (int p : prices) {
            minPrice = min(minPrice, p);       // cheapest day seen so far (buy day)
            best = max(best, p - minPrice);    // sell today
        }
        return best;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](vector<int> v, int exp) { int r = Solution().maxProfit(v); if (r != exp) { ok = false; printf("FAIL 121 got %d exp %d\n", r, exp); } };
    chk({7,1,5,3,6,4}, 5); chk({7,6,4,3,1}, 0);
    mt19937 rng(1);
    for (int t = 0; t < 300; t++) {
        int n = rng() % 8 + 1; vector<int> v(n); for (auto &x : v) x = rng() % 20;
        int b = 0; for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) b = max(b, v[j] - v[i]);
        chk(v, b);
    }
    if (ok) puts("OK 121");
}
