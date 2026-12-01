// LC 2958 Length of Longest Subarray With at Most K Frequency
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxSubarrayLength(vector<int>& nums, int k) {
        unordered_map<int, int> cnt;
        int best = 0, l = 0;
        for (int r = 0; r < (int)nums.size(); r++) {
            cnt[nums[r]]++;
            while (cnt[nums[r]] > k) cnt[nums[l++]]--;   // only nums[r] can exceed k
            best = max(best, r - l + 1);
        }
        return best;
    }
};
// ---- tests ----
int main() {
    Solution sol; bool ok = true;
    vector<int> a = {1,2,3,1,2,3,1,2}, b = {1,2,1,2,1,2,1,2}, c = {5,5,5,5,5,5,5};
    ok &= sol.maxSubarrayLength(a, 2) == 6;
    ok &= sol.maxSubarrayLength(b, 1) == 2;
    ok &= sol.maxSubarrayLength(c, 4) == 4;
    mt19937 rng(41);
    for (int t = 0; t < 400 && ok; t++) {
        int n = rng() % 12 + 1, k = rng() % n + 1; vector<int> v(n); for (int& x : v) x = rng() % 4;
        int br = 0;
        for (int i = 0; i < n; i++) { map<int,int> f; for (int j = i; j < n; j++) { if (++f[v[j]] > k) break; br = max(br, j - i + 1); } }
        if (sol.maxSubarrayLength(v, k) != br) ok = false;
    }
    puts(ok ? "OK 2958" : "FAIL 2958");
}
