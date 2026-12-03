// LC 2860 Happy Students
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int countWays(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        int n = nums.size(), ways = 0;
        // a valid group of size k must be exactly the k smallest values:
        // selected ones need nums < k, unselected ones need nums > k
        for (int k = 0; k <= n; k++) {
            bool selOk = (k == 0) || nums[k - 1] < k;     // largest selected is below k
            bool restOk = (k == n) || nums[k] > k;        // smallest unselected is above k
            if (selOk && restOk) ways++;
        }
        return ways;
    }
};
// ---- tests ----
int brute(vector<int> a) {
    int n = a.size(), c = 0;
    for (int m = 0; m < (1 << n); m++) {
        int k = __builtin_popcount(m); bool ok = true;
        for (int i = 0; i < n; i++) if ((m >> i & 1) ? !(k > a[i]) : !(k < a[i])) ok = false;
        c += ok;
    }
    return c;
}
int main() {
    bool ok = true;
    { vector<int> a{1,1}; ok &= Solution().countWays(a) == 2; }
    { vector<int> a{6,0,3,3,6,7,2,7}; ok &= Solution().countWays(a) == 3; }
    mt19937 rng(37);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 10; vector<int> a(n); for (auto& x : a) x = rng() % n;
        int b = brute(a);
        if (Solution().countWays(a) != b) ok = false;
    }
    cout << (ok ? "OK 2860" : "FAIL 2860") << "\n";
}
