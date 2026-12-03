// LC 2348 Number of Zero-Filled Subarrays
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long zeroFilledSubarray(vector<int>& nums) {
        long long ans = 0, run = 0;   // run = number of consecutive zeros ending here
        for (int x : nums) {
            run = (x == 0) ? run + 1 : 0;
            ans += run;               // each zero ends 'run' new zero-filled subarrays
        }
        return ans;
    }
};
// ---- tests ----
long long brute(const vector<int>& a) {
    long long c = 0; int n = a.size();
    for (int i = 0; i < n; i++) for (int j = i; j < n && a[j] == 0; j++) c++;
    return c;
}
int main() {
    bool ok = true;
    { vector<int> a{1,3,0,0,2,0,0,4}; ok &= Solution().zeroFilledSubarray(a) == 6; }
    { vector<int> a{0,0,0,2,0,0}; ok &= Solution().zeroFilledSubarray(a) == 9; }
    { vector<int> a{2,10,2019}; ok &= Solution().zeroFilledSubarray(a) == 0; }
    mt19937 rng(17);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 12; vector<int> a(n); for (auto &x : a) x = (int)(rng() % 3) - 1;
        if (Solution().zeroFilledSubarray(a) != brute(a)) ok = false;
    }
    cout << (ok ? "OK 2348" : "FAIL 2348") << "\n";
}
