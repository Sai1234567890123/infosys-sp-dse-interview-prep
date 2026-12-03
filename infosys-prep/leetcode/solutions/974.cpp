// LC 974 Subarray Sums Divisible by K
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int subarraysDivByK(vector<int>& nums, int k) {
        vector<int> cnt(k, 0);
        cnt[0] = 1;                            // empty prefix
        int pre = 0, ans = 0;
        for (int x : nums) {
            pre = ((pre + x) % k + k) % k;     // prefix sum mod k, kept non-negative
            ans += cnt[pre];                   // equal remainders -> the subarray between them is divisible
            cnt[pre]++;
        }
        return ans;
    }
};
// ---- tests ----
int main() {
    bool ok = true; Solution s;
    { vector<int> a{4,5,0,-2,-3,1}; if (s.subarraysDivByK(a, 5) != 7) ok = false; }
    { vector<int> a{5}; if (s.subarraysDivByK(a, 9) != 0) ok = false; }
    mt19937 rng(24);
    for (int t = 0; t < 500 && ok; t++) {
        int n = rng() % 12 + 1, k = rng() % 6 + 2; vector<int> a(n); for (auto &x : a) x = (int)(rng() % 21) - 10;
        int e = 0; for (int i = 0; i < n; i++) { int sm = 0; for (int j = i; j < n; j++) { sm += a[j]; if (sm % k == 0) e++; } }
        if (s.subarraysDivByK(a, k) != e) ok = false;
    }
    puts(ok ? "OK 974" : "FAIL 974");
}
