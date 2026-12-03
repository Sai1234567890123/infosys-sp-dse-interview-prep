// LC 2598 Smallest Missing Non-negative Integer After Operations
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int findSmallestInteger(vector<int>& nums, int value) {
        // An element can become any number with the same remainder mod value.
        vector<int> cnt(value, 0);
        for (int x : nums) cnt[((x % value) + value) % value]++;   // fix negative remainders
        // Build 0, 1, 2, ... greedily: m needs an unused element with remainder m % value.
        for (int m = 0;; m++) {
            int r = m % value;
            if (cnt[r] == 0) return m;
            cnt[r]--;
        }
    }
};
// ---- tests ----
int bestMex;
void rec(const vector<int>& a, int v, int i, vector<int>& used, int lim) {
    if (i == (int)a.size()) { int m = 0; while (m <= lim && used[m]) m++; bestMex = max(bestMex, m); return; }
    rec(a, v, i + 1, used, lim);                                   // leave this element out of 0..lim
    for (int t = 0; t <= lim; t++) if (((t - a[i]) % v + v) % v == 0) { used[t]++; rec(a, v, i + 1, used, lim); used[t]--; }
}
int main() {
    bool ok = true;
    vector<tuple<vector<int>, int, int>> tests = {{{1,-10,7,13,6,8}, 5, 4}, {{1,-10,7,13,6,8}, 7, 2}};
    for (auto& [a, v, exp] : tests) {
        int got = Solution().findSmallestInteger(a, v);
        if (got != exp) { ok = false; cout << "FAIL 2598 got " << got << " exp " << exp << "\n"; }
    }
    mt19937 rng(2598);
    for (int t = 0; t < 400 && ok; t++) {
        int n = rng() % 6 + 1, v = rng() % 4 + 1; vector<int> a(n); for (auto& x : a) x = (int)(rng() % 21) - 10;
        int lim = n; vector<int> used(lim + 2, 0); bestMex = 0; rec(a, v, 0, used, lim);
        int g = Solution().findSmallestInteger(a, v);
        if (g != bestMex) { ok = false; cout << "FAIL 2598 random got " << g << " exp " << bestMex << "\n"; }
    }
    if (ok) cout << "OK 2598\n";
}
