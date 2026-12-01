// LC 3355 Zero Array Transformation I
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool isZeroArray(vector<int>& nums, vector<vector<int>>& queries) {
        int n = nums.size();
        vector<int> diff(n + 1, 0);
        for (auto& q : queries) { diff[q[0]]++; diff[q[1] + 1]--; }  // each query covers [l,r] once
        int cover = 0;
        for (int i = 0; i < n; i++) {
            cover += diff[i];                    // how many queries can decrement index i
            if (cover < nums[i]) return false;   // not enough decrements available
        }
        return true;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<int> a{1,0,1}; vector<vector<int>> q{{0,2}}; ok &= Solution().isZeroArray(a,q) == true; }
    { vector<int> a{4,3,2,1}; vector<vector<int>> q{{1,3},{0,2}}; ok &= Solution().isZeroArray(a,q) == false; }
    mt19937 rng(8);
    for (int t = 0; t < 300 && ok; t++) {
        int n = 1 + rng() % 6, m = 1 + rng() % 5; vector<int> a(n); for (auto& x : a) x = rng() % 3;
        vector<vector<int>> q(m); vector<int> c(n, 0);
        for (auto& v : q) { int l = rng() % n, r = l + rng() % (n - l); v = {l, r}; for (int i = l; i <= r; i++) c[i]++; }
        bool e = true; for (int i = 0; i < n; i++) if (c[i] < a[i]) e = false;
        ok &= Solution().isZeroArray(a,q) == e;
    }
    puts(ok ? "OK 3355" : "FAIL 3355");
}
