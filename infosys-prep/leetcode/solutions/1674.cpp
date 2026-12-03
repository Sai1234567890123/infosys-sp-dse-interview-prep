// LC 1674 Minimum Moves to Make Array Complementary
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minMoves(vector<int>& nums, int limit) {
        int n = nums.size();
        // diff[T] describes how the cost of target sum T changes; T ranges over 2..2*limit
        vector<int> diff(2 * limit + 2, 0);
        for (int i = 0; i < n / 2; i++) {
            int a = min(nums[i], nums[n - 1 - i]), b = max(nums[i], nums[n - 1 - i]);
            diff[2] += 2;                 // by default 2 moves for this pair
            diff[a + 1] -= 1;             // T in [a+1, b+limit]: changing one number is enough
            diff[b + limit + 1] += 1;
            diff[a + b] -= 1;             // T == a+b: no move needed
            diff[a + b + 1] += 1;
        }
        int best = INT_MAX, cur = 0;
        for (int T = 2; T <= 2 * limit; T++) { cur += diff[T]; best = min(best, cur); }
        return best;
    }
};
// ---- tests ----
int brute(vector<int>& a, int lim) {
    int n = a.size(), best = INT_MAX;
    for (int T = 2; T <= 2 * lim; T++) {
        int c = 0;
        for (int i = 0; i < n / 2; i++) {
            int x = a[i], y = a[n - 1 - i];
            if (x + y == T) continue;
            if ((T - x >= 1 && T - x <= lim) || (T - y >= 1 && T - y <= lim)) c += 1; else c += 2;
        }
        best = min(best, c);
    }
    return best;
}
int main() {
    bool ok = true;
    auto chk = [&](vector<int> a, int lim, int exp) { int r = Solution().minMoves(a, lim); if (r != exp) { ok = false; cout << "got " << r << " exp " << exp << "\n"; } };
    chk({1,2,4,3}, 4, 1);
    chk({1,2,2,1}, 2, 2);
    chk({1,2,1,2}, 2, 0);
    mt19937 rng(29);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 2 * (1 + rng() % 5), lim = 1 + rng() % 8; vector<int> a(n);
        for (auto &x : a) x = 1 + rng() % lim;
        chk(a, lim, brute(a, lim));
    }
    cout << (ok ? "OK 1674" : "FAIL 1674") << "\n";
}
