// LC 3315 Construct the Minimum Bitwise Array II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> minBitwiseArray(vector<int>& nums) {
        vector<int> ans;
        for (int p : nums) {
            // x | (x+1) sets the lowest 0 bit of x, so the result is always odd: 2 is impossible
            if (p == 2) { ans.push_back(-1); continue; }
            int t = 0;
            while (p >> t & 1) t++;               // p ends with t ones (t >= 1)
            ans.push_back(p - (1 << (t - 1)));    // clear the highest bit of that trailing run
        }
        return ans;
    }
};
// ---- tests ----
int main() {
    Solution sol; bool ok = true;
    vector<int> a = {2,3,5,7}, b = {11,13,31};
    ok &= sol.minBitwiseArray(a) == vector<int>({-1,1,4,3});
    ok &= sol.minBitwiseArray(b) == vector<int>({9,12,15});
    for (int p = 2; p <= 3000 && ok; p++) {   // check all values (primality not needed by the formula)
        int exp = -1; for (int x = 0; x <= p; x++) if ((x | (x + 1)) == p) { exp = x; break; }
        vector<int> v = {p};
        if (p % 2 == 1 || p == 2) if (sol.minBitwiseArray(v)[0] != exp) ok = false;
    }
    puts(ok ? "OK 3315" : "FAIL 3315");
}
