// LC 2044 Count Number of Maximum Bitwise-OR Subsets
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int countMaxOrSubsets(vector<int>& nums) {
        int target = 0;
        for (int x : nums) target |= x;          // OR of everything is the maximum possible
        int n = nums.size(), cnt = 0;
        for (int mask = 1; mask < (1 << n); mask++) {
            int v = 0;
            for (int i = 0; i < n; i++) if (mask >> i & 1) v |= nums[i];
            if (v == target) cnt++;
        }
        return cnt;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    vector<pair<vector<int>, int>> tc = {{{3,1},2},{{2,2,2},7},{{3,2,1,5},6}};
    for (auto& [a, e] : tc) if (Solution().countMaxOrSubsets(a) != e) { ok = false; cout << "FAIL 2044\n"; }
    if (ok) cout << "OK 2044\n";
}
