// LC 3420 Count Non-Decreasing Subarrays After K Operations
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long countNonDecreasingSubarrays(vector<int>& nums, int k) {
        int n = nums.size();
        // cost of window [l, r] = sum over i of (max(nums[l..i]) - nums[i])
        //                       = S - sum(nums[l..r]), where S = sum of prefix maxima.
        // The window's prefix maxima form blocks; dq holds each block's starting index (values increasing).
        deque<int> dq;
        long long S = 0, sum = 0, ans = 0;
        int r = n - 1;
        auto blockEnd = [&](size_t idx) { return idx + 1 < dq.size() ? dq[idx + 1] - 1 : r; };
        for (int l = n - 1; l >= 0; l--) {
            // nums[l] becomes the prefix max for every block it is >= to
            while (!dq.empty() && nums[dq.front()] <= nums[l]) {
                int p = dq.front();
                S -= (long long)nums[p] * (blockEnd(0) - p + 1);
                dq.pop_front();
            }
            int end = dq.empty() ? r : dq.front() - 1;
            S += (long long)nums[l] * (end - l + 1);
            dq.push_front(l);
            sum += nums[l];
            // too expensive: shrink from the right (cost only falls when the window shrinks)
            while (S - sum > k) {
                S -= nums[dq.back()];                 // position r leaves the last block
                sum -= nums[r];
                if (dq.back() == r) dq.pop_back();
                r--;
            }
            ans += r - l + 1;                         // all windows [l, l..r] are fine
        }
        return ans;
    }
};
// ---- tests ----
long long brute(vector<int>& a, int k) {
    int n = a.size(); long long c = 0;
    for (int l = 0; l < n; l++) { long long mx = 0, cost = 0; for (int r = l; r < n; r++) { mx = max(mx, (long long)a[r]); cost += mx - a[r]; if (cost <= k) c++; } }
    return c;
}
int main() {
    bool ok = true;
    { vector<int> a{6,3,1,2,4,4}; ok &= Solution().countNonDecreasingSubarrays(a, 7) == 17; }
    { vector<int> a{6,3,1,3,6}; ok &= Solution().countNonDecreasingSubarrays(a, 4) == 12; }
    if (!ok) cout << "FAIL 3420 examples\n";
    mt19937 rng(3420);
    for (int it = 0; it < 1000 && ok; it++) {
        int n = 1 + rng() % 12, k = 1 + rng() % 15; vector<int> a(n); for (auto& x : a) x = 1 + rng() % 8;
        if (Solution().countNonDecreasingSubarrays(a, k) != brute(a, k)) { ok = false; cout << "FAIL 3420 brute\n"; }
    }
    { vector<int> a(100000); for (int i = 0; i < 100000; i++) a[i] = 1000000000 - i; volatile long long x = Solution().countNonDecreasingSubarrays(a, 1000000000); (void)x; }
    cout << (ok ? "OK 3420" : "FAIL 3420") << "\n";
}
