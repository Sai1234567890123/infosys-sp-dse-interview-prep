// LC 638 Shopping Offers
#include <bits/stdc++.h>
using namespace std;
class Solution {
    unordered_map<int, int> memo;                    // encoded needs (base 11) -> cheapest cost
    int encode(const vector<int>& v) { int c = 0; for (int x : v) c = c * 11 + x; return c; }
    int dfs(vector<int>& price, vector<vector<int>>& special, vector<int>& needs) {
        int key = encode(needs);
        auto it = memo.find(key);
        if (it != memo.end()) return it->second;
        int n = price.size(), best = 0;
        for (int i = 0; i < n; i++) best += price[i] * needs[i];   // buy everything at list price
        for (auto& sp : special) {
            bool fits = true;                        // never buy more than needed
            for (int i = 0; i < n; i++) if (sp[i] > needs[i]) { fits = false; break; }
            if (!fits) continue;
            for (int i = 0; i < n; i++) needs[i] -= sp[i];
            best = min(best, sp[n] + dfs(price, special, needs));
            for (int i = 0; i < n; i++) needs[i] += sp[i];         // undo
        }
        return memo[key] = best;
    }
public:
    int shoppingOffers(vector<int>& price, vector<vector<int>>& special, vector<int>& needs) {
        memo.clear();
        vector<vector<int>> useful;                  // drop offers that are not cheaper than list price
        int n = price.size();
        for (auto& sp : special) {
            int list = 0; for (int i = 0; i < n; i++) list += sp[i] * price[i];
            if (sp[n] < list) useful.push_back(sp);
        }
        return dfs(price, useful, needs);
    }
};
// ---- tests ----
int brute(vector<int>& price, vector<vector<int>>& special, vector<int>& needs) {   // bottom-up over all vectors <= needs
    int n = price.size(), total = 1; vector<int> mul(n);
    for (int i = n - 1; i >= 0; i--) { mul[i] = total; total *= needs[i] + 1; }
    vector<int> dp(total, INT_MAX); dp[0] = 0;
    vector<vector<int>> offers = special;
    for (int i = 0; i < n; i++) { vector<int> o(n + 1, 0); o[i] = 1; o[n] = price[i]; offers.push_back(o); }
    for (int code = 1; code < total; code++) {
        vector<int> v(n); for (int i = 0; i < n; i++) v[i] = code / mul[i] % (needs[i] + 1);
        for (auto& o : offers) {
            bool fit = true, nonzero = false; int prev = code;
            for (int i = 0; i < n; i++) { if (o[i] > v[i]) fit = false; if (o[i]) nonzero = true; prev -= o[i] * mul[i]; }
            if (fit && nonzero && dp[prev] != INT_MAX) dp[code] = min(dp[code], dp[prev] + o[n]);
        }
    }
    return dp[total - 1];
}
int main() {
    bool ok = true;
    { vector<int> p{2,5}, nd{3,2}; vector<vector<int>> sp{{3,0,5},{1,2,10}}; ok &= Solution().shoppingOffers(p, sp, nd) == 14; }
    { vector<int> p{2,3,4}, nd{1,2,1}; vector<vector<int>> sp{{1,1,0,4},{2,2,1,9}}; ok &= Solution().shoppingOffers(p, sp, nd) == 11; }
    if (!ok) { cout << "FAIL 638 examples\n"; return 0; }
    mt19937 rng(59);
    for (int it = 0; it < 300; it++) {
        int n = 1 + rng() % 4; vector<int> p(n), nd(n); for (int i = 0; i < n; i++) { p[i] = rng() % 8; nd[i] = rng() % 5; }
        int s = 1 + rng() % 5; vector<vector<int>> sp(s, vector<int>(n + 1));
        for (auto& o : sp) { bool nz = false; for (int i = 0; i < n; i++) { o[i] = rng() % 3; nz |= o[i] > 0; } if (!nz) o[0] = 1; o[n] = rng() % 15; }
        if (Solution().shoppingOffers(p, sp, nd) != brute(p, sp, nd)) { cout << "FAIL 638 brute\n"; return 0; }
    }
    { // timing: worst-ish case, 6 items, needs 10 each, 100 cheap small offers
        vector<int> p(6, 10), nd(6, 10); vector<vector<int>> sp(100, vector<int>(7));
        for (auto& o : sp) { for (int i = 0; i < 6; i++) o[i] = rng() % 2; o[0] = 1; o[6] = 1 + rng() % 5; }
        auto t0 = clock(); Solution().shoppingOffers(p, sp, nd);
        if (double(clock() - t0) / CLOCKS_PER_SEC > 2.0) { cout << "FAIL 638 slow\n"; return 0; }
    }
    cout << "OK 638\n";
}
