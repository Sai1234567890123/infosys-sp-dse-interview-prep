// LC 2909 Minimum Sum of Mountain Triplets II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumSum(vector<int>& nums) {
        int n = nums.size();
        vector<int> suf(n);                       // suf[i] = min of nums[i..n-1]
        suf[n - 1] = nums[n - 1];
        for (int i = n - 2; i >= 0; i--) suf[i] = min(suf[i + 1], nums[i]);
        long long best = LLONG_MAX;
        int pre = nums[0];                        // min of nums[0..j-1]
        for (int j = 1; j + 1 < n; j++) {
            // the peak j pairs best with the smallest value on each side
            if (pre < nums[j] && suf[j + 1] < nums[j]) best = min(best, (long long)pre + nums[j] + suf[j + 1]);
            pre = min(pre, nums[j]);
        }
        return best == LLONG_MAX ? -1 : (int)best;
    }
};
// ---- tests ----
int brute(vector<int>& a) {
    int n = a.size(); long long b = LLONG_MAX;
    for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) for (int k = j + 1; k < n; k++) if (a[i] < a[j] && a[k] < a[j]) b = min(b, (long long)a[i] + a[j] + a[k]);
    return b == LLONG_MAX ? -1 : (int)b;
}
int main() {
    bool ok = true;
    { vector<int> a{8,6,1,5,3}; ok &= Solution().minimumSum(a) == 9; }
    { vector<int> a{5,4,8,7,10,2}; ok &= Solution().minimumSum(a) == 13; }
    { vector<int> a{6,5,4,3,4,5}; ok &= Solution().minimumSum(a) == -1; }
    if (!ok) cout << "FAIL 2909 examples\n";
    mt19937 rng(2909);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 3 + rng() % 10; vector<int> a(n); for (auto& x : a) x = 1 + rng() % 10;
        if (Solution().minimumSum(a) != brute(a)) { ok = false; cout << "FAIL 2909 brute\n"; }
    }
    cout << (ok ? "OK 2909" : "FAIL 2909") << "\n";
}
