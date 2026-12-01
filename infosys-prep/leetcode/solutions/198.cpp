// LC 198 House Robber
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int rob(vector<int>& nums) {
        int prev2 = 0, prev1 = 0;   // best up to house i-2 and i-1
        for (int x : nums) {
            int cur = max(prev1, prev2 + x);   // skip house i, or rob it on top of best up to i-2
            prev2 = prev1;
            prev1 = cur;
        }
        return prev1;
    }
};
// ---- tests ----
int brute(const vector<int>& a) { int n = a.size(), b = 0; for (int m = 0; m < (1 << n); m++) { if (m & (m >> 1)) continue; int s = 0; for (int i = 0; i < n; i++) if (m >> i & 1) s += a[i]; b = max(b, s); } return b; }
int main() {
    bool ok = true;
    { vector<int> a{1,2,3,1}; ok &= Solution().rob(a) == 4; }
    { vector<int> a{2,7,9,3,1}; ok &= Solution().rob(a) == 12; }
    mt19937 rng(198);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 12; vector<int> a(n); for (auto &x : a) x = rng() % 20;
        if (Solution().rob(a) != brute(a)) ok = false;
    }
    cout << (ok ? "OK 198" : "FAIL 198") << "\n";
}
