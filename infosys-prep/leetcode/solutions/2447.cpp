// LC 2447 Number of Subarrays With GCD Equal to K
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int subarrayGCD(vector<int>& nums, int k) {
        int n = nums.size(), ans = 0;
        for (int i = 0; i < n; i++) {
            int g = 0;                          // gcd(0, x) = x
            for (int j = i; j < n; j++) {
                g = __gcd(g, nums[j]);          // gcd of nums[i..j]
                if (g % k != 0) break;          // gcd only shrinks: k can never divide it again
                if (g == k) ans++;
            }
        }
        return ans;
    }
};
// ---- tests ----
int brute(vector<int> a, int k) {
    int n = a.size(), c = 0;
    for (int i = 0; i < n; i++) for (int j = i; j < n; j++) {
        int g = 0; for (int t = i; t <= j; t++) g = __gcd(g, a[t]);
        if (g == k) c++;
    }
    return c;
}
int main() {
    bool ok = true;
    { vector<int> a{9,3,1,2,6,3}; ok &= Solution().subarrayGCD(a, 3) == 4; }
    { vector<int> a{4}; ok &= Solution().subarrayGCD(a, 7) == 0; }
    mt19937 rng(7);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 9; vector<int> a(n); for (auto &x : a) x = 1 + rng() % 24;
        int k = 1 + rng() % 8;
        if (Solution().subarrayGCD(a, k) != brute(a, k)) ok = false;
    }
    cout << (ok ? "OK 2447" : "FAIL 2447") << "\n";
}
