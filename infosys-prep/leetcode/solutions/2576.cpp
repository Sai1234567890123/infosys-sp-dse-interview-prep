// LC 2576 Find the Maximum Number of Marked Indices
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxNumOfMarkedIndices(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        int n = nums.size(), i = 0;              // i walks the smaller half
        // with k pairs, the best choice pairs the k smallest with the k largest,
        // so match the lower half greedily against the upper half
        for (int j = (n + 1) / 2; j < n && i < n / 2; j++)
            if (2LL * nums[i] <= nums[j]) i++;
        return 2 * i;
    }
};
// ---- tests ----
int brute(const vector<int>& a) {
    int n = a.size(); vector<int> f(1 << n, 0);       // f[mask] = max pairs using only indices in mask
    for (int mask = 1; mask < (1 << n); mask++) {
        int i = __builtin_ctz(mask), rest = mask & ~(1 << i);
        f[mask] = f[rest];                              // leave i unmarked
        for (int j = 0; j < n; j++) if (rest >> j & 1)
            if (2LL * a[i] <= a[j] || 2LL * a[j] <= a[i]) f[mask] = max(f[mask], 1 + f[rest & ~(1 << j)]);
    }
    return 2 * f[(1 << n) - 1];
}
int main() {
    bool ok = true;
    { vector<int> a{3,5,2,4}; ok &= Solution().maxNumOfMarkedIndices(a) == 2; }
    { vector<int> a{9,2,5,4}; ok &= Solution().maxNumOfMarkedIndices(a) == 4; }
    { vector<int> a{7,6,8}; ok &= Solution().maxNumOfMarkedIndices(a) == 0; }
    if (!ok) cout << "FAIL 2576 example\n";
    mt19937 rng(73);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 10; vector<int> a(n); for (auto &x : a) x = 1 + rng() % 20;
        auto c = a;
        if (Solution().maxNumOfMarkedIndices(c) != brute(a)) { ok = false; cout << "FAIL 2576 brute\n"; }
    }
    if (ok) cout << "OK 2576\n";
}
