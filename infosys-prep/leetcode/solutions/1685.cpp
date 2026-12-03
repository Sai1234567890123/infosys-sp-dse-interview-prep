// LC 1685 Sum of Absolute Differences in a Sorted Array
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> getSumAbsoluteDifferences(vector<int>& nums) {
        int n = nums.size();
        long long total = 0;
        for (int x : nums) total += x;
        vector<int> res(n);
        long long left = 0;                                  // sum of nums[0..i-1]
        for (int i = 0; i < n; i++) {
            long long right = total - left - nums[i];        // sum of nums[i+1..n-1]
            // sorted: elements on the left are <= nums[i], elements on the right are >= nums[i]
            long long v = (long long)nums[i] * i - left + right - (long long)nums[i] * (n - 1 - i);
            res[i] = (int)v;
            left += nums[i];
        }
        return res;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](vector<int> a, vector<int> exp) {
        if (Solution().getSumAbsoluteDifferences(a) != exp) { ok = false; cout << "FAIL 1685\n"; }
    };
    chk({2,3,5}, {4,3,5});
    chk({1,4,6,8,10}, {24,15,13,15,21});
    mt19937 rng(113);
    for (int it = 0; it < 500; it++) {
        int n = 2 + rng() % 10; vector<int> a(n); for (auto& x : a) x = 1 + rng() % 20;
        sort(a.begin(), a.end());
        vector<int> exp(n); for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) exp[i] += abs(a[i] - a[j]);
        chk(a, exp);
    }
    cout << (ok ? "OK 1685" : "FAIL 1685") << "\n";
}
