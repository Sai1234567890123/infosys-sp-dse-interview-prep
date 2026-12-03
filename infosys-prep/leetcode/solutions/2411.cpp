// LC 2411 Smallest Subarrays With Maximum Bitwise OR
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> smallestSubarrays(vector<int>& nums) {
        int n = nums.size();
        vector<int> nearest(31, -1);     // nearest[b] = smallest index >= i whose value has bit b set
        vector<int> ans(n);
        for (int i = n - 1; i >= 0; i--) {
            for (int b = 0; b < 31; b++) if (nums[i] >> b & 1) nearest[b] = i;
            int reach = i;               // must extend far enough to pick up every bit available to the right
            for (int b = 0; b < 31; b++) reach = max(reach, nearest[b]);
            ans[i] = reach - i + 1;
        }
        return ans;
    }
};
// ---- tests ----
vector<int> brute(const vector<int>& a) {
    int n = a.size(); vector<int> r(n);
    for (int i = 0; i < n; i++) { int full = 0; for (int j = i; j < n; j++) full |= a[j]; int cur = 0; for (int j = i; j < n; j++) { cur |= a[j]; if (cur == full) { r[i] = j - i + 1; break; } } }
    return r;
}
int main() {
    bool ok = true;
    { vector<int> a{1,0,2,1,3}; ok &= Solution().smallestSubarrays(a) == vector<int>{3,3,2,2,1}; }
    { vector<int> a{1,2}; ok &= Solution().smallestSubarrays(a) == vector<int>{2,1}; }
    mt19937 rng(151);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 12; vector<int> a(n); for (auto &x : a) x = rng() % 3 == 0 ? 0 : (int)(rng() % 32);
        if (Solution().smallestSubarrays(a) != brute(a)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 2411" : "FAIL 2411") << "\n";
}
