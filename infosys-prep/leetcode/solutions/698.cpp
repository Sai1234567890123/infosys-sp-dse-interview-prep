// LC 698 Partition to K Equal Sum Subsets
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool canPartitionKSubsets(vector<int>& nums, int k) {
        int n = nums.size(), total = accumulate(nums.begin(), nums.end(), 0);
        if (total % k) return false;
        int target = total / k;
        for (int x : nums) if (x > target) return false;
        // fill[mask] = sum in the current (unfinished) subset after using elements of mask, -1 = unreachable
        vector<int> fill(1 << n, -1);
        fill[0] = 0;
        for (int mask = 0; mask < (1 << n); mask++) {
            if (fill[mask] < 0) continue;
            for (int i = 0; i < n; i++) {
                if (mask >> i & 1) continue;
                int next = mask | 1 << i;
                if (fill[next] >= 0) continue;                    // already reached (value is the same)
                if (fill[mask] + nums[i] <= target)
                    fill[next] = (fill[mask] + nums[i]) % target; // completed subset -> start next one at 0
            }
        }
        return fill[(1 << n) - 1] == 0;
    }
};
// ---- tests ----
bool brute(const vector<int>& a, int k) {           // try all k^n bucket assignments, each bucket non-empty
    int n = a.size(); long long total = 1; for (int i = 0; i < n; i++) total *= k;
    for (long long code = 0; code < total; code++) {
        vector<int> s(k, 0), c(k, 0); long long x = code;
        for (int i = 0; i < n; i++) { s[x % k] += a[i]; c[x % k]++; x /= k; }
        bool g = true; for (int b = 0; b < k; b++) if (s[b] != s[0] || c[b] == 0) g = false;
        if (g) return true;
    }
    return false;
}
int main() {
    bool ok = true;
    { vector<int> a{4,3,2,3,5,2,1}; ok &= Solution().canPartitionKSubsets(a, 4) == true; }
    { vector<int> a{1,2,3,4}; ok &= Solution().canPartitionKSubsets(a, 3) == false; }
    if (!ok) { cout << "FAIL 698 examples\n"; return 0; }
    mt19937 rng(61);
    for (int it = 0; it < 400; it++) {
        int n = 1 + rng() % 7, k = 1 + rng() % n; vector<int> a(n); for (auto& x : a) x = 1 + rng() % 5;
        if (Solution().canPartitionKSubsets(a, k) != brute(a, k)) { cout << "FAIL 698 brute\n"; return 0; }
    }
    cout << "OK 698\n";
}
