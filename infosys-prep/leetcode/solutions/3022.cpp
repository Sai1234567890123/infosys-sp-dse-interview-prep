// LC 3022 Minimize OR of Remaining Elements Using Operations
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // fewest merges so that every remaining block has (AND of block) & mask == 0
    int opsNeeded(const vector<int>& nums, int mask) {
        int ops = 0, cur = -1;                          // -1 = all bits set (empty block)
        for (int x : nums) {
            cur &= x & mask;
            if (cur == 0) cur = -1;                     // block done as early as possible, start a new one
            else ops++;                                 // x had to be merged into the block
        }
        return ops;                                     // a leftover open block merges into the previous one
    }
public:
    int minOrAfterOperations(vector<int>& nums, int k) {
        int mask = 0;                                   // bits we manage to force to 0 in the answer
        for (int b = 29; b >= 0; b--) {                 // high bits first: clearing a high bit beats all lower bits
            int cand = mask | (1 << b);
            if (opsNeeded(nums, cand) <= k) mask = cand;
        }
        return ((1 << 30) - 1) & ~mask;
    }
};
// ---- tests ----
// brute: the final array is a split of nums into contiguous blocks (at least n-k of them), value = OR of block ANDs
int brute(vector<int>& a, int k) {
    int n = a.size(), best = INT_MAX;
    for (int cut = 0; cut < (1 << (n - 1)); cut++) {
        int blocks = __builtin_popcount(cut) + 1; if (blocks < n - k) continue;
        int orv = 0, cur = a[0];
        for (int i = 1; i < n; i++) { if (cut >> (i - 1) & 1) { orv |= cur; cur = a[i]; } else cur &= a[i]; }
        orv |= cur; best = min(best, orv);
    }
    return best;
}
int main() {
    bool ok = true;
    auto check = [&](vector<int> a, int k, int exp, const char* name) {
        int r = Solution().minOrAfterOperations(a, k); if (r != exp) { ok = false; cout << name << " got " << r << " exp " << exp << "\n"; }
    };
    check({3,5,3,2,7}, 2, 3, "ex1");
    check({7,3,15,14,2,8}, 4, 2, "ex2");
    check({10,7,10,3,9,14,9,4}, 1, 15, "ex3");
    mt19937 rng(3022);
    for (int it = 0; it < 600 && ok; it++) {
        int n = 1 + rng() % 9, k = rng() % n; vector<int> a(n); for (auto& x : a) x = rng() % 32;
        check(a, k, brute(a, k), "brute");
    }
    cout << (ok ? "OK 3022" : "FAIL 3022") << "\n";
}
