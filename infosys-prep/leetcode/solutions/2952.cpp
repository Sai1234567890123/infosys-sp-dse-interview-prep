// LC 2952 Minimum Number of Coins to be Added
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumAddedCoins(vector<int>& coins, int target) {
        sort(coins.begin(), coins.end());
        long long reach = 0;   // every value in [1, reach] is obtainable so far
        int added = 0;
        size_t i = 0;
        while (reach < target) {
            if (i < coins.size() && coins[i] <= reach + 1) {
                reach += coins[i++];      // coin fits without a gap: range grows to reach + coin
            } else {
                reach += reach + 1;       // gap at reach+1: adding coin reach+1 doubles the range best
                added++;
            }
        }
        return added;
    }
};
// ---- tests ----
bool covers(vector<int> c, int target) {
    vector<char> can(target + 1, 0); can[0] = 1;
    for (int x : c) for (int s = target; s >= x; s--) if (can[s - x]) can[s] = 1;
    for (int s = 1; s <= target; s++) if (!can[s]) return false;
    return true;
}
int brute(vector<int> c, int target) {   // try adding 0,1,2,3,... coins of every value
    for (int k = 0;; k++) {
        vector<int> add(k, 1);
        function<bool(int, int)> rec = [&](int pos, int lo) -> bool {
            if (pos == k) { vector<int> d = c; d.insert(d.end(), add.begin(), add.end()); return covers(d, target); }
            for (int v = lo; v <= target; v++) { add[pos] = v; if (rec(pos + 1, v)) return true; } return false; };
        if (rec(0, 1)) return k;
    }
}
int main() {
    bool ok = true;
    auto chk = [&](vector<int> c, int t, int exp) { int r = Solution().minimumAddedCoins(c, t); if (r != exp) { ok = false; printf("FAIL 2952 got %d exp %d\n", r, exp); } };
    chk({1,4,10}, 19, 2); chk({1,4,10,5,7,19}, 19, 1); chk({1,1,1}, 20, 3);
    mt19937 rng(22);
    for (int t = 0; t < 300; t++) { int tg = rng() % 14 + 1, n = rng() % 4 + 1; vector<int> c(n); for (auto& x : c) x = rng() % tg + 1; chk(c, tg, brute(c, tg)); }
    if (ok) puts("OK 2952");
}
