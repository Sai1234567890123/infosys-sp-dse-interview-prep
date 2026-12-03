// LC 3395 Subsequences with a Unique Middle Mode I
#include <bits/stdc++.h>
using namespace std;
class Solution {
    static long long C2(long long m) { return m < 2 ? 0 : m * (m - 1) / 2; }
public:
    int subsequencesWithMiddleMode(vector<int>& nums) {
        const long long MOD = 1e9 + 7;
        int n = nums.size();
        // compress values
        vector<int> vals(nums); sort(vals.begin(), vals.end()); vals.erase(unique(vals.begin(), vals.end()), vals.end());
        int D = vals.size();
        vector<int> a(n);
        for (int i = 0; i < n; i++) a[i] = lower_bound(vals.begin(), vals.end(), nums[i]) - vals.begin();
        vector<long long> lc(D, 0), rc(D, 0);          // counts left of i / right of i
        for (int v : a) rc[v]++;
        long long ans = 0;
        for (int i = 0; i < n; i++) {
            int x = a[i];
            rc[x]--;                                   // now rc = counts strictly right of i
            long long L = i, R = n - 1 - i, lx = lc[x], rx = rc[x];
            long long lo = L - lx, ro = R - rx;        // non-x elements on each side
            // Let t = number of extra x's among the other 4 picks.
            // t >= 2: x is the unique mode.  t == 0: every value appears once -> no unique mode.
            // t == 1: bad only if some y != x appears at least twice among the 3 non-x picks.
            long long good = C2(L) * C2(R) - C2(lo) * C2(ro);    // all picks minus t == 0
            long long bad = 0;
            for (int y = 0; y < D; y++) {
                if (y == x) continue;
                long long ly = lc[y], ry = rc[y];
                if (ly == 0 && ry == 0) continue;
                // extra x on the left: left = {x, p}, right = {q, r}, all p, q, r non-x
                long long A = ly * (C2(ro) - C2(ro - ry))      // p = y and at least one of q, r = y
                            + (lo - ly) * C2(ry);              // p != y, q = r = y
                // extra x on the right: right = {x, p}, left = {q, r}
                long long B = ry * (C2(lo) - C2(lo - ly))
                            + (ro - ry) * C2(ly);
                bad += lx * A + rx * B;
            }
            ans = (ans + (good - bad) % MOD) % MOD;
            lc[x]++;
        }
        return (int)((ans % MOD + MOD) % MOD);
    }
};
// ---- tests ----
int brute(vector<int>& a) {
    int n = a.size(); long long c = 0;
    for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) for (int k = j + 1; k < n; k++) for (int l = k + 1; l < n; l++) for (int m = l + 1; m < n; m++) {
        int s[5] = {a[i], a[j], a[k], a[l], a[m]}; map<int, int> f; for (int x : s) f[x]++;
        int mid = f[s[2]]; bool uniq = true; for (auto [v, cnt] : f) if (v != s[2] && cnt >= mid) uniq = false;
        if (uniq) c++;
    }
    return c % 1000000007;
}
int main() {
    bool ok = true;
    vector<vector<int>> in = {{1,1,1,1,1,1},{1,2,2,3,3,4},{0,1,2,3,4,5,6,7,8}}; vector<int> out = {6,4,0};
    for (int i = 0; i < 3; i++) if (Solution().subsequencesWithMiddleMode(in[i]) != out[i]) { ok = false; cout << "FAIL 3395 ex" << i + 1 << "\n"; }
    mt19937 rng(27);
    for (int t = 0; t < 400 && ok; t++) {
        int n = rng() % 9 + 5; vector<int> a(n); int r = rng() % 4 + 1; for (auto& x : a) x = rng() % r;
        if (Solution().subsequencesWithMiddleMode(a) != brute(a)) { ok = false; cout << "FAIL 3395 brute\n"; }
    }
    { vector<int> a(1000); for (auto& x : a) x = rng(); auto t0 = clock(); Solution().subsequencesWithMiddleMode(a);
      if ((double)(clock() - t0) / CLOCKS_PER_SEC > 1.0) { ok = false; cout << "FAIL 3395 slow\n"; } }
    if (ok) cout << "OK 3395\n";
}
