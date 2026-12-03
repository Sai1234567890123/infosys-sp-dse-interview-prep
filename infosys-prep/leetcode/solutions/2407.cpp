// LC 2407 Longest Increasing Subsequence II
#include <bits/stdc++.h>
using namespace std;
class Solution {
    int sz;
    vector<int> t;                                 // iterative max segment tree over values
    void update(int pos, int val) {
        for (t[pos += sz] = val; pos > 1; pos >>= 1) t[pos >> 1] = max(t[pos], t[pos ^ 1]);
    }
    int query(int l, int r) {                      // max on [l, r]
        int res = 0;
        for (l += sz, r += sz + 1; l < r; l >>= 1, r >>= 1) {
            if (l & 1) res = max(res, t[l++]);
            if (r & 1) res = max(res, t[--r]);
        }
        return res;
    }
public:
    int lengthOfLIS(vector<int>& nums, int k) {
        int mx = *max_element(nums.begin(), nums.end());
        sz = mx + 1; t.assign(2 * sz, 0);
        int ans = 0;
        for (int x : nums) {
            // best length ending at a value in [x-k, x-1] (strictly smaller, gap at most k)
            int best = query(max(0, x - k), x - 1) + 1;
            update(x, best);                        // best only grows for a value, so overwrite is safe
            ans = max(ans, best);
        }
        return ans;
    }
};
// ---- tests ----
int brute(vector<int>& a, int k) {
    int n = a.size(), r = 0; vector<int> d(n, 1);
    for (int i = 0; i < n; i++) { for (int j = 0; j < i; j++) if (a[j] < a[i] && a[i] - a[j] <= k) d[i] = max(d[i], d[j] + 1); r = max(r, d[i]); }
    return r;
}
int main() {
    bool ok = true;
    { vector<int> a{4,2,1,4,3,4,5,8,15}; ok &= Solution().lengthOfLIS(a, 3) == 5; }
    { vector<int> a{7,4,5,1,8,12,4,7}; ok &= Solution().lengthOfLIS(a, 5) == 4; }
    { vector<int> a{1,5}; ok &= Solution().lengthOfLIS(a, 1) == 1; }
    if (!ok) cout << "FAIL 2407 examples\n";
    mt19937 rng(2407);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 15, k = 1 + rng() % 5; vector<int> a(n); for (auto& x : a) x = 1 + rng() % 12;
        if (Solution().lengthOfLIS(a, k) != brute(a, k)) { ok = false; cout << "FAIL 2407 brute\n"; }
    }
    cout << (ok ? "OK 2407" : "FAIL 2407") << "\n";
}
