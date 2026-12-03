// LC 2762 Continuous Subarrays
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long continuousSubarrays(vector<int>& nums) {
        deque<int> mx, mn;                           // indices; values decreasing in mx, increasing in mn
        long long ans = 0;
        for (int l = 0, r = 0; r < (int)nums.size(); r++) {
            while (!mx.empty() && nums[mx.back()] <= nums[r]) mx.pop_back();
            mx.push_back(r);
            while (!mn.empty() && nums[mn.back()] >= nums[r]) mn.pop_back();
            mn.push_back(r);
            while (nums[mx.front()] - nums[mn.front()] > 2) {   // window max - min too big: shrink
                l++;
                if (mx.front() < l) mx.pop_front();
                if (mn.front() < l) mn.pop_front();
            }
            ans += r - l + 1;                        // every subarray ending at r and starting in [l, r]
        }
        return ans;
    }
};
// ---- tests ----
long long brute(const vector<int>& a) {
    int n = a.size(); long long c = 0;
    for (int i = 0; i < n; i++) { int lo = a[i], hi = a[i];
        for (int j = i; j < n; j++) { lo = min(lo, a[j]); hi = max(hi, a[j]); if (hi - lo <= 2) c++; else break; } }
    return c;
}
int main() {
    bool ok = true;
    { vector<int> a{5,4,2,4}; ok &= Solution().continuousSubarrays(a) == 8; }
    { vector<int> a{1,2,3}; ok &= Solution().continuousSubarrays(a) == 6; }
    if (!ok) { cout << "FAIL 2762 examples\n"; return 0; }
    mt19937 rng(139);
    for (int it = 0; it < 500; it++) {
        int n = 1 + rng() % 15; vector<int> a(n); for (auto& x : a) x = 1 + rng() % 7;
        if (Solution().continuousSubarrays(a) != brute(a)) { cout << "FAIL 2762 brute\n"; return 0; }
    }
    cout << "OK 2762\n";
}
