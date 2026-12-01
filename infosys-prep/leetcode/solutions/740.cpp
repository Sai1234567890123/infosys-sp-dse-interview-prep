// LC 740 Delete and Earn
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int deleteAndEarn(vector<int>& nums) {
        int mx = *max_element(nums.begin(), nums.end());
        vector<int> gain(mx + 1, 0);              // gain[v] = v * (count of v): taking v means taking all copies
        for (int x : nums) gain[x] += x;
        int take = 0, skip = 0;                   // house robber over values 0..mx
        for (int v = 0; v <= mx; v++) {
            int nt = skip + gain[v];              // take v: v-1 must have been skipped
            skip = max(skip, take);
            take = nt;
        }
        return max(take, skip);
    }
};
// ---- tests ----
int main() {
    Solution sol; bool ok = true;
    vector<int> a = {3,4,2}, b = {2,2,3,3,3,4};
    ok &= sol.deleteAndEarn(a) == 6;
    ok &= sol.deleteAndEarn(b) == 9;
    mt19937 rng(32);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 10 + 1; vector<int> v(n); for (int& x : v) x = rng() % 10 + 1;
        int best = 0;
        for (int m = 0; m < (1 << 11); m++) {      // chosen value set with no two adjacent values
            if (m & (m >> 1)) continue;
            int s = 0; for (int x : v) if (m >> x & 1) s += x;
            best = max(best, s);
        }
        if (sol.deleteAndEarn(v) != best) ok = false;
    }
    puts(ok ? "OK 740" : "FAIL 740");
}
