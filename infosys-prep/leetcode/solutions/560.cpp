// LC 560 Subarray Sum Equals K
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int subarraySum(vector<int>& nums, int k) {
        unordered_map<int, int> seen;   // prefix sum -> how many times it occurred
        seen[0] = 1;                    // empty prefix
        int sum = 0, ans = 0;
        for (int v : nums) {
            sum += v;
            // subarray (j, i] sums to k  <=>  prefix[j] = sum - k
            auto it = seen.find(sum - k);
            if (it != seen.end()) ans += it->second;
            seen[sum]++;
        }
        return ans;
    }
};
// ---- tests ----
int brute(vector<int> a, int k) { int n = a.size(), r = 0; for (int i = 0; i < n; i++) { int s = 0; for (int j = i; j < n; j++) { s += a[j]; r += s == k; } } return r; }
int main() {
    bool ok = true;
    auto chk = [&](vector<int> a, int k, int exp) { int r = Solution().subarraySum(a, k); if (r != exp) { ok = false; printf("FAIL 560 got %d exp %d\n", r, exp); } };
    chk({1,1,1}, 2, 2); chk({1,2,3}, 3, 2);
    mt19937 rng(23);
    for (int t = 0; t < 400; t++) { int n = rng() % 12 + 1; vector<int> a(n); for (auto& v : a) v = (int)(rng() % 7) - 3; int k = (int)(rng() % 7) - 3; chk(a, k, brute(a, k)); }
    if (ok) puts("OK 560");
}
