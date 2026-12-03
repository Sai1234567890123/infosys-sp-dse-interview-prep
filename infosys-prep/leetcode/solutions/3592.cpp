// LC 3592 Inverse Coin Change
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> findCoins(vector<int>& numWays) {
        int n = numWays.size();
        vector<long long> ways(n + 1, 0);   // ways[s] using the coins chosen so far (all < current amount)
        ways[0] = 1;
        vector<int> coins;
        for (int i = 1; i <= n; i++) {
            // adding coin i can only add exactly one new way to make amount i (the single coin i)
            long long diff = numWays[i - 1] - ways[i];
            if (diff == 1) {
                coins.push_back(i);
                for (int s = i; s <= n; s++) ways[s] += ways[s - i];   // unbounded knapsack update
            } else if (diff != 0) {
                return {};                                           // impossible
            }
        }
        return coins;
    }
};
// ---- tests ----
vector<long long> waysOf(const vector<int>& coins, int n) {
    vector<long long> w(n + 1, 0); w[0] = 1;
    for (int c : coins) for (int s = c; s <= n; s++) w[s] += w[s - c];
    return w;
}
int main() {
    bool ok = true;
    { vector<int> w{0,1,0,2,0,3,0,4,0,5}; ok &= Solution().findCoins(w) == vector<int>({2,4,6}); }
    { vector<int> w{1,2,2,3,4}; ok &= Solution().findCoins(w) == vector<int>({1,2,5}); }
    { vector<int> w{1,2,3,4,15}; ok &= Solution().findCoins(w).empty(); }
    mt19937 rng(31);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 8; vector<int> w(n);
        if (rng() % 2) {          // from a real coin set
            vector<int> cs; for (int c = 1; c <= n; c++) if (rng() % 2) cs.push_back(c);
            auto ww = waysOf(cs, n); for (int i = 0; i < n; i++) w[i] = ww[i + 1];
            if (rng() % 3 == 0) w[rng() % n] += (int)(rng() % 3) - 1;
            for (auto& v : w) v = max(v, 0);
        } else for (auto& v : w) v = rng() % 4;
        // brute: try every subset of {1..n}
        bool exists = false;
        for (int mask = 0; mask < (1 << n) && !exists; mask++) {
            vector<int> cs; for (int c = 1; c <= n; c++) if (mask >> (c - 1) & 1) cs.push_back(c);
            auto ww = waysOf(cs, n); bool same = true; for (int i = 0; i < n; i++) if (ww[i + 1] != w[i]) same = false;
            exists |= same;
        }
        auto got = Solution().findCoins(w);
        if (!exists) { if (!got.empty()) ok = false; }
        else { if (got.empty()) { bool allZero = true; for (int v : w) if (v) allZero = false; if (!allZero) ok = false; }
               auto ww = waysOf(got, n); for (int i = 0; i < n; i++) if (ww[i + 1] != w[i]) ok = false; }
    }
    cout << (ok ? "OK 3592" : "FAIL 3592") << "\n";
}
