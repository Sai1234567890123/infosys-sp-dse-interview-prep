// LC 2568 Minimum Impossible OR
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minImpossibleOR(vector<int>& nums) {
        // A power of two 2^b can only be an OR if 2^b itself is in nums (OR never loses bits).
        // If 1, 2, ..., 2^(b-1) are all present, every number below 2^b is expressible.
        unordered_set<int> s(nums.begin(), nums.end());
        int p = 1;
        while (s.count(p)) p <<= 1;
        return p;
    }
};
// ---- tests ----
int main() {
    Solution sol; bool ok = true;
    vector<int> a = {2,1}, b = {5,3,2};
    ok &= sol.minImpossibleOR(a) == 4;
    ok &= sol.minImpossibleOR(b) == 1;
    mt19937 rng(44);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 8 + 1; vector<int> v(n); for (int& x : v) x = rng() % 20 + 1;
        set<int> e;
        for (int m = 1; m < (1 << n); m++) { int o = 0; for (int i = 0; i < n; i++) if (m >> i & 1) o |= v[i]; e.insert(o); }
        int x = 1; while (e.count(x)) x++;
        if (sol.minImpossibleOR(v) != x) ok = false;
    }
    puts(ok ? "OK 2568" : "FAIL 2568");
}
