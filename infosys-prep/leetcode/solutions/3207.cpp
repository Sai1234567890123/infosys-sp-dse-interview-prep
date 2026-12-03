// LC 3207 Maximum Points After Enemy Battles
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long maximumPoints(vector<int>& enemyEnergies, int currentEnergy) {
        long long mn = *min_element(enemyEnergies.begin(), enemyEnergies.end());
        if (currentEnergy < mn) return 0;          // cannot win even one point
        // after the first point, absorb (mark) every enemy except the weakest,
        // then spend all energy repeatedly fighting the weakest one
        long long total = currentEnergy;
        for (int e : enemyEnergies) total += e;
        total -= mn;
        return total / mn;
    }
};
// ---- tests ----
long long brute(vector<int> e, int cur) {
    int n = e.size(); long long S = cur; for (int x : e) S += x;
    // f[mask][energy] = max points with these enemies marked and this energy
    vector<vector<long long>> f(1 << n, vector<long long>(S + 1, -1)); f[0][cur] = 0; long long best = 0;
    for (int m = 0; m < (1 << n); m++) for (long long en = S; en >= 0; en--) { long long p = f[m][en]; if (p < 0) continue; best = max(best, p);
        for (int i = 0; i < n; i++) if (!(m >> i & 1)) {
            if (en >= e[i]) f[m][en - e[i]] = max(f[m][en - e[i]], p + 1);          // fight enemy i
            if (p >= 1) f[m | 1 << i][en + e[i]] = max(f[m | 1 << i][en + e[i]], p); // absorb enemy i
        } }
    return best;
}
int main() {
    bool ok = true;
    auto chk = [&](vector<int> v, int c, long long exp) { long long r = Solution().maximumPoints(v, c); if (r != exp) { ok = false; printf("FAIL 3207 got %lld exp %lld\n", r, exp); } };
    chk({3,2,2}, 2, 3); chk({2}, 10, 5);
    mt19937 rng(19);
    for (int t = 0; t < 300; t++) {
        int n = rng() % 4 + 1, c = rng() % 8; vector<int> v(n); for (auto &x : v) x = rng() % 6 + 1;
        chk(v, c, brute(v, c));
    }
    if (ok) puts("OK 3207");
}
