// LC 334 Increasing Triplet Subsequence
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool increasingTriplet(vector<int>& nums) {
        long long first = LLONG_MAX, second = LLONG_MAX;   // smallest end of length-1 / length-2 chains
        for (int x : nums) {
            if (x <= first) first = x;
            else if (x <= second) second = x;   // some earlier value < x exists
            else return true;                   // x > second > (an earlier first)
        }
        return false;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](vector<int> v, bool exp) { bool r = Solution().increasingTriplet(v); if (r != exp) { ok = false; printf("FAIL 334 got %d exp %d\n", r, exp); } };
    chk({1,2,3,4,5}, true); chk({5,4,3,2,1}, false); chk({2,1,5,0,4,6}, true); chk({INT_MAX, INT_MIN, INT_MAX}, false);
    mt19937 rng(21);
    for (int t = 0; t < 400; t++) {
        int n = rng() % 8 + 1; vector<int> v(n); for (auto &x : v) x = rng() % 5;
        bool e = false; for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) for (int k = j + 1; k < n; k++) if (v[i] < v[j] && v[j] < v[k]) e = true;
        chk(v, e);
    }
    if (ok) puts("OK 334");
}
