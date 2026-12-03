// LC 3583 Count Special Triplets
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int specialTriplets(vector<int>& nums) {
        const long long MOD = 1e9 + 7;
        const int MX = 200001;
        vector<long long> left(MX, 0), right(MX, 0);
        for (int x : nums) right[x]++;
        long long res = 0;
        for (int x : nums) {                          // treat x as the middle element j
            right[x]--;                               // x is no longer to the right
            int t = 2 * x;                            // need nums[i] == nums[k] == 2 * x
            res = (res + left[t] * right[t]) % MOD;
            left[x]++;
        }
        return (int)res;
    }
};
// ---- tests ----
int main() {
    Solution sol; bool ok = true;
    vector<int> a = {6,3,6}, b = {0,1,0,0}, c = {8,4,2,8,4};
    ok &= sol.specialTriplets(a) == 1;
    ok &= sol.specialTriplets(b) == 1;
    ok &= sol.specialTriplets(c) == 2;
    mt19937 rng(19);
    for (int t = 0; t < 400 && ok; t++) {
        int n = rng() % 10 + 3; vector<int> v(n); for (int& x : v) x = rng() % 5;
        int br = 0;
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) for (int k = j + 1; k < n; k++)
            br += (v[i] == 2 * v[j] && v[k] == 2 * v[j]);
        if (sol.specialTriplets(v) != br) ok = false;
    }
    vector<int> big(100000, 100000);
    ok &= sol.specialTriplets(big) == 0;
    puts(ok ? "OK 3583" : "FAIL 3583");
}
