// LC 1819 Number of Different Subsequences GCDs
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int countDifferentSubsequenceGCDs(vector<int>& nums) {
        int mx = *max_element(nums.begin(), nums.end());
        vector<bool> present(mx + 1, false);
        for (int x : nums) present[x] = true;
        int count = 0;
        for (int g = 1; g <= mx; g++) {
            // g is achievable iff the gcd of ALL present multiples of g equals g
            int cur = 0;
            for (int m = g; m <= mx && cur != g; m += g)
                if (present[m]) cur = gcd(cur, m);
            if (cur == g) count++;
        }
        return count;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<int> a{6,10,3}; ok &= Solution().countDifferentSubsequenceGCDs(a) == 5; }
    { vector<int> a{5,15,40,5,6}; ok &= Solution().countDifferentSubsequenceGCDs(a) == 7; }
    if (!ok) { cout << "FAIL 1819 examples\n"; return 0; }
    mt19937 rng(73);
    for (int it = 0; it < 400; it++) {
        int n = 1 + rng() % 10; vector<int> a(n); int lim = 1 + rng() % 60; for (auto &x : a) x = 1 + rng() % lim;
        set<int> g; for (int mask = 1; mask < (1 << n); mask++) { int c = 0; for (int i = 0; i < n; i++) if (mask >> i & 1) c = gcd(c, a[i]); g.insert(c); }
        if (Solution().countDifferentSubsequenceGCDs(a) != (int)g.size()) { cout << "FAIL 1819 brute\n"; return 0; }
    }
    cout << "OK 1819\n";
}
