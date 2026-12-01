// LC 2012 Sum of Beauty in the Array
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int sumOfBeauties(vector<int>& nums) {
        int n = nums.size();
        vector<int> sufMin(n);                    // sufMin[i] = min of nums[i..n-1]
        sufMin[n - 1] = nums[n - 1];
        for (int i = n - 2; i >= 0; i--) sufMin[i] = min(sufMin[i + 1], nums[i]);
        int preMax = nums[0], total = 0;          // preMax = max of nums[0..i-1]
        for (int i = 1; i + 1 < n; i++) {
            if (preMax < nums[i] && nums[i] < sufMin[i + 1]) total += 2;      // bigger than all left, smaller than all right
            else if (nums[i - 1] < nums[i] && nums[i] < nums[i + 1]) total += 1;   // only beats its neighbours
            preMax = max(preMax, nums[i]);
        }
        return total;
    }
};
// ---- tests ----
int brute(vector<int>& a) {
    int n = a.size(), t = 0;
    for (int i = 1; i + 1 < n; i++) {
        bool all = true;
        for (int j = 0; j < i; j++) for (int k = i + 1; k < n; k++) if (!(a[j] < a[i] && a[i] < a[k])) all = false;
        if (all) t += 2; else if (a[i - 1] < a[i] && a[i] < a[i + 1]) t += 1;
    }
    return t;
}
int main() {
    bool ok = true;
    { vector<int> a{1,2,3}; ok &= Solution().sumOfBeauties(a) == 2; }
    { vector<int> a{2,4,6,4}; ok &= Solution().sumOfBeauties(a) == 1; }
    { vector<int> a{3,2,1}; ok &= Solution().sumOfBeauties(a) == 0; }
    if (!ok) cout << "FAIL 2012 examples\n";
    mt19937 rng(2012);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 3 + rng() % 9; vector<int> a(n); for (auto& x : a) x = 1 + rng() % 10;
        if (Solution().sumOfBeauties(a) != brute(a)) { ok = false; cout << "FAIL 2012 brute\n"; }
    }
    cout << (ok ? "OK 2012" : "FAIL 2012") << "\n";
}
