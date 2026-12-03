// LC 795 Number of Subarrays with Bounded Maximum
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int numSubarrayBoundedMax(vector<int>& nums, int left, int right) {
        // atMost(b) = number of subarrays whose elements are all <= b
        auto atMost = [&](long long b) {
            long long total = 0, run = 0;
            for (int x : nums) {
                run = (x <= b) ? run + 1 : 0;   // run = length of the all-<=b block ending here
                total += run;
            }
            return total;
        };
        // max in [left, right]  =  (max <= right) minus (max <= left-1)
        return (int)(atMost(right) - atMost((long long)left - 1));
    }
};
// ---- tests ----
int brute(const vector<int>& a, int l, int r) {
    int c = 0, n = a.size();
    for (int i = 0; i < n; i++) { int mx = INT_MIN; for (int j = i; j < n; j++) { mx = max(mx, a[j]); c += (mx >= l && mx <= r); } }
    return c;
}
int main() {
    bool ok = true;
    { vector<int> a{2,1,4,3}; ok &= Solution().numSubarrayBoundedMax(a, 2, 3) == 3; }
    { vector<int> a{2,9,2,5,6}; ok &= Solution().numSubarrayBoundedMax(a, 2, 8) == 7; }
    mt19937 rng(157);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 12; vector<int> a(n); for (auto &x : a) x = rng() % 10;
        int l = rng() % 10, r = l + rng() % 5;
        if (Solution().numSubarrayBoundedMax(a, l, r) != brute(a, l, r)) ok = false;
    }
    cout << (ok ? "OK 795" : "FAIL 795") << "\n";
}
