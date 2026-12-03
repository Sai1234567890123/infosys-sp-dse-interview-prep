// LC 1833 Maximum Ice Cream Bars
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxIceCream(vector<int>& costs, int coins) {
        // counting sort (the problem asks for it): costs are at most 1e5
        int mx = *max_element(costs.begin(), costs.end());
        vector<int> cnt(mx + 1, 0);
        for (int c : costs) cnt[c]++;
        int bought = 0;
        for (int c = 1; c <= mx; c++) {
            if (cnt[c] == 0) continue;
            int take = min(cnt[c], coins / c);   // buy as many of the cheapest price as affordable
            bought += take;
            coins -= take * c;
            if (take < cnt[c]) break;            // can't afford this price, so nothing pricier either
        }
        return bought;
    }
};
// ---- tests ----
int brute(vector<int> c, int coins) { sort(c.begin(), c.end()); int b = 0; for (int x : c) { if (x > coins) break; coins -= x; b++; } return b; }
int main() {
    bool ok = true;
    { vector<int> a{1,3,2,4,1}; ok &= Solution().maxIceCream(a, 7) == 4; }
    { vector<int> a{10,6,8,7,7,8}; ok &= Solution().maxIceCream(a, 5) == 0; }
    { vector<int> a{1,6,3,1,2,5}; ok &= Solution().maxIceCream(a, 20) == 6; }
    mt19937 rng(1833);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 10; vector<int> a(n); for (auto &x : a) x = 1 + rng() % 10; int coins = 1 + rng() % 40;
        int exp = brute(a, coins); if (Solution().maxIceCream(a, coins) != exp) ok = false;
    }
    cout << (ok ? "OK 1833" : "FAIL 1833") << "\n";
}
