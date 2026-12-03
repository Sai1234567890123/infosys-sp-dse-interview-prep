// LC 1648 Sell Diminishing-Valued Colored Balls
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxProfit(vector<int>& inventory, int orders) {
        const long long MOD = 1e9 + 7;
        // count of balls worth more than T, i.e. what we sell if we cut every color down to T
        auto above = [&](long long T) {
            long long s = 0;
            for (int v : inventory) if (v > T) { s += v - T; if (s > orders) break; }
            return s;
        };
        // smallest T with above(T) <= orders: sell everything above T, the rest at price T
        long long lo = 0, hi = *max_element(inventory.begin(), inventory.end());
        while (lo < hi) {
            long long mid = (lo + hi) / 2;
            if (above(mid) <= orders) hi = mid; else lo = mid + 1;
        }
        long long T = lo, sold = 0, total = 0;
        for (int v : inventory) if (v > T) {
            sold += v - T;
            total = (total + (long long)(v + T + 1) * (v - T) / 2 % MOD) % MOD;   // v + (v-1) + ... + (T+1)
        }
        total = (total + (orders - sold) % MOD * (T % MOD)) % MOD;              // leftover orders sell at price T
        return (int)total;
    }
};
// ---- tests ----
long long brute(vector<int> inv, int orders) {
    priority_queue<int> pq(inv.begin(), inv.end()); long long s = 0;
    while (orders--) { int v = pq.top(); pq.pop(); s += v; pq.push(v - 1); }
    return s % 1000000007;
}
int main() {
    bool ok = true;
    auto check = [&](vector<int> inv, int orders, long long exp, const char* name) {
        int r = Solution().maxProfit(inv, orders); if (r != exp) { ok = false; cout << name << " got " << r << " exp " << exp << "\n"; }
    };
    check({2,5}, 4, 14, "ex1");
    check({3,5}, 6, 19, "ex2");
    mt19937 rng(1648);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 5; vector<int> inv(n); long long sum = 0; for (auto& x : inv) { x = 1 + rng() % 10; sum += x; }
        int orders = 1 + rng() % sum;
        check(inv, orders, brute(inv, orders), "brute");
    }
    {   // sell 1e9 + (1e9-1) + ... + 1 = 5e8 * (1e9+1)
        vector<int> inv{1000000000};
        check(inv, 1000000000, (500000000LL * 1000000001LL) % 1000000007, "big");
    }
    cout << (ok ? "OK 1648" : "FAIL 1648") << "\n";
}
