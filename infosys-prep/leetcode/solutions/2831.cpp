// LC 2831 Find the Longest Equal Subarray
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int longestEqualSubarray(vector<int>& nums, int k) {
        int n = nums.size(), ans = 0;
        vector<vector<int>> pos(n + 1);              // pos[v] = indices holding value v (values are 1..n)
        for (int i = 0; i < n; i++) pos[nums[i]].push_back(i);
        for (auto& p : pos) {
            // keep p[l..r]; everything else between p[l] and p[r] must be deleted
            for (int l = 0, r = 0; r < (int)p.size(); r++) {
                while ((p[r] - p[l] + 1) - (r - l + 1) > k) l++;   // too many deletions: shrink
                ans = max(ans, r - l + 1);
            }
        }
        return ans;
    }
};
// ---- tests ----
int brute(const vector<int>& a, int k) {
    int n = a.size(), best = 0;
    for (int i = 0; i < n; i++) for (int j = i; j < n; j++) for (int v = 1; v <= n; v++) {
        int c = 0; for (int x = i; x <= j; x++) c += a[x] == v;
        if ((j - i + 1) - c <= k) best = max(best, c);
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{1,3,2,3,1,3}; ok &= Solution().longestEqualSubarray(a, 3) == 3; }
    { vector<int> a{1,1,2,2,1,1}; ok &= Solution().longestEqualSubarray(a, 2) == 4; }
    if (!ok) { cout << "FAIL 2831 examples\n"; return 0; }
    mt19937 rng(113);
    for (int it = 0; it < 400; it++) {
        int n = 1 + rng() % 12, k = rng() % (n + 1); vector<int> a(n); for (auto& x : a) x = 1 + rng() % min(n, 3);
        if (Solution().longestEqualSubarray(a, k) != brute(a, k)) { cout << "FAIL 2831 brute\n"; return 0; }
    }
    cout << "OK 2831\n";
}
