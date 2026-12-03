// LC 2972 Count the Number of Incremovable Subarrays II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long incremovableSubarrayCount(vector<int>& nums) {
        int n = nums.size();
        int i = 0;                                   // nums[0..i] is the longest strictly increasing prefix
        while (i + 1 < n && nums[i] < nums[i + 1]) i++;
        if (i == n - 1) return (long long)n * (n + 1) / 2;   // already increasing: every subarray works
        // removals that reach the end: kept prefix can be nums[0..l] for l = -1..i -> i+2 choices
        long long ans = i + 2;
        // removals that keep a non-empty suffix nums[j..n-1] (must be strictly increasing)
        for (int j = n - 1; j == n - 1 || nums[j] < nums[j + 1]; j--) {
            while (i >= 0 && nums[i] >= nums[j]) i--;     // prefix end must be < nums[j]; i only moves left
            ans += i + 2;                                 // prefix ends l = -1..i
            if (j == 0) break;
        }
        return ans;
    }
};
// ---- tests ----
long long brute(const vector<int>& a) {
    int n = a.size(); long long c = 0;
    for (int l = 0; l < n; l++) for (int r = l; r < n; r++) {
        vector<int> b; for (int t = 0; t < n; t++) if (t < l || t > r) b.push_back(a[t]);
        bool inc = true; for (size_t t = 1; t < b.size(); t++) if (b[t - 1] >= b[t]) inc = false;
        c += inc;
    }
    return c;
}
int main() {
    bool ok = true;
    { vector<int> a{1,2,3,4}; ok &= Solution().incremovableSubarrayCount(a) == 10; }
    { vector<int> a{6,5,7,8}; ok &= Solution().incremovableSubarrayCount(a) == 7; }
    { vector<int> a{8,7,6,6}; ok &= Solution().incremovableSubarrayCount(a) == 3; }
    mt19937 rng(13);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 9; vector<int> a(n); for (auto &x : a) x = 1 + rng() % 8;
        if (Solution().incremovableSubarrayCount(a) != brute(a)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 2972" : "FAIL 2972") << "\n";
}
