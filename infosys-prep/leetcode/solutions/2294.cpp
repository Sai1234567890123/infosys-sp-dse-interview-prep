// LC 2294 Partition Array Such That Maximum Difference Is K
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int partitionArray(vector<int>& nums, int k) {
        // a subsequence may pick any elements, so order does not matter: sort
        sort(nums.begin(), nums.end());
        int groups = 0;
        long long start = LLONG_MIN;                 // smallest value of the current group
        for (int x : nums) {
            if (groups == 0 || x - start > k) {      // x does not fit: open a new group starting at x
                groups++;
                start = x;
            }
        }
        return groups;
    }
};
// ---- tests ----
int brute(vector<int> a, int k) {   // try every set partition
    int n = a.size(), best = INT_MAX; vector<int> g(n);
    function<void(int, int)> rec = [&](int i, int used) {
        if (used >= best) return;
        if (i == n) {
            for (int t = 0; t < used; t++) { int mx = INT_MIN, mn = INT_MAX; for (int j = 0; j < n; j++) if (g[j] == t) { mx = max(mx, a[j]); mn = min(mn, a[j]); } if (mx - mn > k) return; }
            best = used; return;
        }
        for (int t = 0; t <= used; t++) { g[i] = t; rec(i + 1, max(used, t + 1)); }
    };
    rec(0, 0); return best;
}
int main() {
    bool ok = true;
    { vector<int> a{3,6,1,2,5}; ok &= Solution().partitionArray(a, 2) == 2; }
    { vector<int> a{1,2,3}; ok &= Solution().partitionArray(a, 1) == 2; }
    { vector<int> a{2,2,4,5}; ok &= Solution().partitionArray(a, 0) == 3; }
    mt19937 rng(137);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 1 + rng() % 7; vector<int> a(n); for (auto& x : a) x = rng() % 10;
        int k = rng() % 4; int b = brute(a, k);
        if (Solution().partitionArray(a, k) != b) ok = false;
    }
    cout << (ok ? "OK 2294" : "FAIL 2294") << "\n";
}
