// LC 3181 Maximum Total Reward Using Operations II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxTotalReward(vector<int>& rewardValues) {
        // You may add v only while the current total x < v, so the final total is < 2 * max value.
        // Take values in increasing order (any valid set can be taken that way) and keep a bitset
        // of reachable totals: from each reachable x < v we can reach x + v.
        const int N = 100000;                          // totals are < 2 * 5e4
        sort(rewardValues.begin(), rewardValues.end());
        rewardValues.erase(unique(rewardValues.begin(), rewardValues.end()), rewardValues.end());
        bitset<N> dp; dp[0] = 1;
        for (int v : rewardValues) {
            bitset<N> low = (dp << (N - v)) >> (N - v);  // keep only totals x < v
            dp |= low << v;                              // add v to each of them
        }
        for (int x = N - 1; x >= 0; x--) if (dp[x]) return x;
        return 0;
    }
};
// ---- tests ----
int brute(vector<int> a) {
    sort(a.begin(), a.end()); int n = a.size(), best = 0;
    for (int m = 0; m < (1 << n); m++) {          // a subset taken in increasing order
        int x = 0; bool okk = true;
        for (int i = 0; i < n; i++) if (m >> i & 1) { if (a[i] <= x) { okk = false; break; } x += a[i]; }
        if (okk) best = max(best, x);
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a = {1,1,3,3}; if (Solution().maxTotalReward(a) != 4) { ok = false; cout << "FAIL 3181 ex1\n"; } }
    { vector<int> a = {1,6,4,3,2}; if (Solution().maxTotalReward(a) != 11) { ok = false; cout << "FAIL 3181 ex2\n"; } }
    mt19937 rng(32);
    for (int t = 0; t < 400 && ok; t++) {
        int n = rng() % 12 + 1; vector<int> a(n); for (auto& x : a) x = rng() % 40 + 1;
        if (Solution().maxTotalReward(a) != brute(a)) { ok = false; cout << "FAIL 3181 brute\n"; }
    }
    { vector<int> a(50000); for (int i = 0; i < 50000; i++) a[i] = i + 1; a[49998] = 1; auto t0 = clock(); Solution().maxTotalReward(a);
      if ((double)(clock() - t0) / CLOCKS_PER_SEC > 2.0) { ok = false; cout << "FAIL 3181 slow\n"; } }
    if (ok) cout << "OK 3181\n";
}
