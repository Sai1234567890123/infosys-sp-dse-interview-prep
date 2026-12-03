// LC 2861 Maximum Number of Alloys
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxNumberOfAlloys(int n, int k, int budget, vector<vector<int>>& composition, vector<int>& stock, vector<int>& cost) {
        int best = 0;
        for (auto &comp : composition) {                       // all alloys must come from one machine
            // money needed for x alloys grows with x, so binary search the largest affordable x
            auto price = [&](long long x) {
                long long total = 0;
                for (int j = 0; j < n; j++) {
                    long long need = comp[j] * x - stock[j];   // units still missing after using stock
                    if (need > 0) total += need * cost[j];
                    if (total > budget) break;                 // already too expensive
                }
                return total;
            };
            long long lo = 0, hi = (long long)budget + *max_element(stock.begin(), stock.end());   // safe upper bound
            while (lo < hi) {
                long long mid = (lo + hi + 1) / 2;
                if (price(mid) <= budget) lo = mid; else hi = mid - 1;
            }
            best = max(best, (int)lo);
        }
        return best;
    }
};
// ---- tests ----
int brute(int n, int budget, vector<vector<int>>& comp, vector<int>& stock, vector<int>& cost) {
    int best = 0;
    for (auto &c : comp) for (int x = 1; ; x++) {
        long long t = 0; for (int j = 0; j < n; j++) t += max(0LL, (long long)c[j] * x - stock[j]) * cost[j];
        if (t > budget) break;
        best = max(best, x);
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<vector<int>> c{{1,1,1},{1,1,10}}; vector<int> s{0,0,0}, co{1,2,3}; ok &= Solution().maxNumberOfAlloys(3, 2, 15, c, s, co) == 2; }
    { vector<vector<int>> c{{1,1,1},{1,1,10}}; vector<int> s{0,0,100}, co{1,2,3}; ok &= Solution().maxNumberOfAlloys(3, 2, 15, c, s, co) == 5; }
    { vector<vector<int>> c{{2,1},{1,2},{1,1}}; vector<int> s{1,1}, co{5,5}; ok &= Solution().maxNumberOfAlloys(2, 3, 10, c, s, co) == 2; }
    mt19937 rng(23);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 4, k = 1 + rng() % 3, budget = rng() % 50;
        vector<vector<int>> c(k, vector<int>(n)); for (auto &r : c) for (auto &x : r) x = 1 + rng() % 5;
        vector<int> s(n), co(n); for (auto &x : s) x = rng() % 20; for (auto &x : co) x = 1 + rng() % 5;
        if (Solution().maxNumberOfAlloys(n, k, budget, c, s, co) != brute(n, budget, c, s, co)) ok = false;
    }
    cout << (ok ? "OK 2861" : "FAIL 2861") << "\n";
}
