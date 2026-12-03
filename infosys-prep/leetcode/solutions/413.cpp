// LC 413 Arithmetic Slices
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int numberOfArithmeticSlices(vector<int>& nums) {
        int ans = 0, cur = 0;   // cur = number of arithmetic slices ending at index i
        for (int i = 2; i < (int)nums.size(); i++) {
            if (nums[i] - nums[i-1] == nums[i-1] - nums[i-2])
                cur++;          // every slice ending at i-1 extends, plus the new length-3 slice
            else
                cur = 0;
            ans += cur;
        }
        return ans;
    }
};
// ---- tests ----
int brute(const vector<int>& a) {
    int n = a.size(), c = 0;
    for (int i = 0; i < n; i++) for (int j = i + 2; j < n; j++) {
        bool ar = true;
        for (int t = i + 2; t <= j; t++) if (a[t] - a[t-1] != a[i+1] - a[i]) ar = false;
        c += ar;
    }
    return c;
}
int main() {
    bool ok = true;
    vector<pair<vector<int>, int>> tests = {{{1,2,3,4}, 3}, {{1}, 0}};
    for (auto& [a, exp] : tests) {
        int got = Solution().numberOfArithmeticSlices(a);
        if (got != exp) { ok = false; cout << "FAIL 413 got " << got << " exp " << exp << "\n"; }
    }
    mt19937 rng(413);
    for (int t = 0; t < 500 && ok; t++) {
        int n = rng() % 10 + 1; vector<int> a(n); for (auto& x : a) x = rng() % 3;
        int g = Solution().numberOfArithmeticSlices(a), b = brute(a);
        if (g != b) { ok = false; cout << "FAIL 413 random got " << g << " exp " << b << "\n"; }
    }
    if (ok) cout << "OK 413\n";
}
