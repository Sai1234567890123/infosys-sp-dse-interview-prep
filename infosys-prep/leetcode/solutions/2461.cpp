// LC 2461 Maximum Sum of Distinct Subarrays With Length K
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long maximumSubarraySum(vector<int>& nums, int k) {
        unordered_map<int, int> cnt;          // value -> count inside the window
        long long sum = 0, best = 0;
        for (int r = 0; r < (int)nums.size(); r++) {
            cnt[nums[r]]++; sum += nums[r];
            if (r >= k) {                     // slide: drop nums[r-k]
                if (--cnt[nums[r - k]] == 0) cnt.erase(nums[r - k]);
                sum -= nums[r - k];
            }
            if (r >= k - 1 && (int)cnt.size() == k) best = max(best, sum);  // all k distinct
        }
        return best;
    }
};
// ---- tests ----
int main() {
    Solution sol; bool ok = true;
    vector<int> a = {1,5,4,2,9,9,9}, b = {4,4,4};
    ok &= sol.maximumSubarraySum(a, 3) == 15;
    ok &= sol.maximumSubarraySum(b, 3) == 0;
    mt19937 rng(31);
    for (int t = 0; t < 400 && ok; t++) {
        int n = rng() % 10 + 1, k = rng() % n + 1; vector<int> v(n); for (int& x : v) x = rng() % 6 + 1;
        long long br = 0;
        for (int i = 0; i + k <= n; i++) { set<int> s(v.begin() + i, v.begin() + i + k); if ((int)s.size() == k) br = max(br, accumulate(v.begin() + i, v.begin() + i + k, 0LL)); }
        if (sol.maximumSubarraySum(v, k) != br) ok = false;
    }
    puts(ok ? "OK 2461" : "FAIL 2461");
}
