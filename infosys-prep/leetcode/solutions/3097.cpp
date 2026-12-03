// LC 3097 Shortest Subarray With OR at Least K II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumSubarrayLength(vector<int>& nums, int k) {
        int n = nums.size(), best = INT_MAX;
        int bitCnt[31] = {0};                      // how many elements in the window have each bit set
        auto orValue = [&]() {                     // OR of the window rebuilt from the bit counts
            int v = 0;
            for (int b = 0; b < 31; b++) if (bitCnt[b]) v |= 1 << b;
            return v;
        };
        for (int l = 0, r = 0; r < n; r++) {
            for (int b = 0; b < 31; b++) if (nums[r] >> b & 1) bitCnt[b]++;
            // shrink from the left while the window is still special (OR only drops when shrinking)
            while (l <= r && orValue() >= k) {
                best = min(best, r - l + 1);
                for (int b = 0; b < 31; b++) if (nums[l] >> b & 1) bitCnt[b]--;
                l++;
            }
        }
        return best == INT_MAX ? -1 : best;
    }
};
// ---- tests ----
int brute(vector<int>& a, int k) {
    int n = a.size(), best = INT_MAX;
    for (int i = 0; i < n; i++) { int v = 0; for (int j = i; j < n; j++) { v |= a[j]; if (v >= k) { best = min(best, j - i + 1); break; } } }
    return best == INT_MAX ? -1 : best;
}
int main() {
    bool ok = true;
    auto chk = [&](vector<int> a, int k, int exp) { int r = Solution().minimumSubarrayLength(a, k); if (r != exp) { ok = false; cout << "got " << r << " exp " << exp << "\n"; } };
    chk({1,2,3}, 2, 1);
    chk({2,1,8}, 10, 3);
    chk({1,2}, 0, 1);
    mt19937 rng(37);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 10; vector<int> a(n); for (auto &x : a) x = rng() % 32;
        int k = rng() % 40; chk(a, k, brute(a, k));
    }
    cout << (ok ? "OK 3097" : "FAIL 3097") << "\n";
}
