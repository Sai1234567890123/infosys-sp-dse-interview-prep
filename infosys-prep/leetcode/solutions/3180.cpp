// LC 3180 Maximum Total Reward Using Operations I
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxTotalReward(vector<int>& rewardValues) {
        // a value v can be taken only when the current total x < v, so take values in increasing order
        sort(rewardValues.begin(), rewardValues.end());
        rewardValues.erase(unique(rewardValues.begin(), rewardValues.end()), rewardValues.end());
        int mx = rewardValues.back();
        vector<char> can(2 * mx, 0);     // can[x] = total x is reachable; any total is < 2 * max
        can[0] = 1;
        for (int v : rewardValues)
            for (int x = v - 1; x >= 0; x--)        // only totals below v may add v
                if (can[x]) can[x + v] = 1;         // x + v >= v, so it is never read again in this pass
        for (int x = 2 * mx - 1; x >= 0; x--) if (can[x]) return x;
        return 0;
    }
};
// ---- tests ----
int brute(vector<int> a) {
    int n = a.size(), best = 0;
    // try every order implicitly: DFS over (mask, total)
    function<void(int, int)> dfs = [&](int mask, int x) {
        best = max(best, x);
        for (int i = 0; i < n; i++) if (!(mask >> i & 1) && a[i] > x) dfs(mask | 1 << i, x + a[i]);
    };
    dfs(0, 0);
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{1,1,3,3}; ok &= Solution().maxTotalReward(a) == 4; }
    { vector<int> a{1,6,4,3,2}; ok &= Solution().maxTotalReward(a) == 11; }
    mt19937 rng(3180);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 7; vector<int> a(n);
        for (auto &x : a) x = 1 + rng() % 20;
        vector<int> c = a;
        if (Solution().maxTotalReward(c) != brute(a)) { ok = false; cout << "FAIL 3180 brute\n"; }
    }
    cout << (ok ? "OK 3180" : "FAIL 3180") << "\n";
}
