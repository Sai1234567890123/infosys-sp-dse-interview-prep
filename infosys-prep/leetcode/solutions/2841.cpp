// LC 2841 Maximum Sum of Almost Unique Subarray
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long maxSum(vector<int>& nums, int m, int k) {
        unordered_map<int, int> cnt;          // value -> count inside the window
        long long sum = 0, best = 0;
        for (int r = 0; r < (int)nums.size(); r++) {
            cnt[nums[r]]++; sum += nums[r];
            if (r >= k) {                     // keep the window at exactly k elements
                if (--cnt[nums[r - k]] == 0) cnt.erase(nums[r - k]);
                sum -= nums[r - k];
            }
            if (r >= k - 1 && (int)cnt.size() >= m) best = max(best, sum);
        }
        return best;
    }
};
// ---- tests ----
int main() {
    Solution sol; bool ok = true;
    vector<int> a = {2,6,7,3,1,7}, b = {5,9,9,2,4,5,4}, c = {1,2,1,2,1,2,1};
    ok &= sol.maxSum(a, 3, 4) == 18;
    ok &= sol.maxSum(b, 1, 3) == 23;
    ok &= sol.maxSum(c, 3, 3) == 0;
    mt19937 rng(37);
    for (int t = 0; t < 400 && ok; t++) {
        int n = rng() % 10 + 1, k = rng() % n + 1, m = rng() % k + 1; vector<int> v(n); for (int& x : v) x = rng() % 5 + 1;
        long long br = 0;
        for (int i = 0; i + k <= n; i++) { set<int> s(v.begin() + i, v.begin() + i + k); if ((int)s.size() >= m) br = max(br, accumulate(v.begin() + i, v.begin() + i + k, 0LL)); }
        if (sol.maxSum(v, m, k) != br) ok = false;
    }
    puts(ok ? "OK 2841" : "FAIL 2841");
}
