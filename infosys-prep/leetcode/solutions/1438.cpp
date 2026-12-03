// LC 1438 Longest Continuous Subarray With Absolute Diff Less Than or Equal to Limit
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int longestSubarray(vector<int>& nums, int limit) {
        deque<int> mx, mn;      // indices; values decreasing in mx, increasing in mn
        int l = 0, best = 0;
        for (int r = 0; r < (int)nums.size(); r++) {
            while (!mx.empty() && nums[mx.back()] <= nums[r]) mx.pop_back();
            while (!mn.empty() && nums[mn.back()] >= nums[r]) mn.pop_back();
            mx.push_back(r); mn.push_back(r);
            // shrink from the left until max - min <= limit
            while (nums[mx.front()] - nums[mn.front()] > limit) {
                l++;
                if (mx.front() < l) mx.pop_front();
                if (mn.front() < l) mn.pop_front();
            }
            best = max(best, r - l + 1);
        }
        return best;
    }
};
// ---- tests ----
int brute(const vector<int>& a, int lim) {
    int n = a.size(), best = 0;
    for (int i = 0; i < n; i++) { int mx = a[i], mn = a[i]; for (int j = i; j < n; j++) { mx = max(mx, a[j]); mn = min(mn, a[j]); if (mx - mn <= lim) best = max(best, j - i + 1); } }
    return best;
}
int main() {
    bool ok = true;
    vector<tuple<vector<int>, int, int>> tests = {{{8,2,4,7}, 4, 2}, {{10,1,2,4,7,2}, 5, 4}, {{4,2,2,2,4,4,2,2}, 0, 3}};
    for (auto& [a, lim, exp] : tests) {
        int got = Solution().longestSubarray(a, lim);
        if (got != exp) { ok = false; cout << "FAIL 1438 got " << got << " exp " << exp << "\n"; }
    }
    mt19937 rng(1438);
    for (int t = 0; t < 500 && ok; t++) {
        int n = rng() % 12 + 1, lim = rng() % 6; vector<int> a(n); for (auto& x : a) x = rng() % 10 + 1;
        int g = Solution().longestSubarray(a, lim), b = brute(a, lim);
        if (g != b) { ok = false; cout << "FAIL 1438 random got " << g << " exp " << b << "\n"; }
    }
    if (ok) cout << "OK 1438\n";
}
