// LC 1877 Minimize Maximum Pair Sum in Array
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minPairSum(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        int n = nums.size(), best = 0;
        // pair smallest with largest, second smallest with second largest, ...
        for (int i = 0; i < n / 2; i++) best = max(best, nums[i] + nums[n - 1 - i]);
        return best;
    }
};
// ---- tests ----
int brute(vector<int> a) {
    if (a.empty()) return 0;
    int best = INT_MAX;
    for (size_t j = 1; j < a.size(); j++) {
        vector<int> r; for (size_t t = 1; t < a.size(); t++) if (t != j) r.push_back(a[t]);
        best = min(best, max(a[0] + a[j], brute(r)));
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{3,5,2,3}; ok &= Solution().minPairSum(a) == 7; }
    { vector<int> a{3,5,4,2,4,6}; ok &= Solution().minPairSum(a) == 8; }
    mt19937 rng(89);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 2 * (1 + rng() % 4); vector<int> a(n); for (auto& x : a) x = 1 + rng() % 20;
        int b = brute(a);
        if (Solution().minPairSum(a) != b) ok = false;
    }
    cout << (ok ? "OK 1877" : "FAIL 1877") << "\n";
}
