// LC 1695 Maximum Erasure Value
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maximumUniqueSubarray(vector<int>& nums) {
        vector<int> seen(10001, 0);             // counts inside the window
        int l = 0, sum = 0, best = 0;
        for (int r = 0; r < (int)nums.size(); r++) {
            while (seen[nums[r]]) {             // duplicate: shrink until nums[r] leaves
                seen[nums[l]]--; sum -= nums[l]; l++;
            }
            seen[nums[r]]++; sum += nums[r];
            best = max(best, sum);
        }
        return best;
    }
};
// ---- tests ----
int main() {
    Solution sol; bool ok = true;
    vector<int> a = {4,2,4,5,6}, b = {5,2,1,2,5,2,1,2,5};
    ok &= sol.maximumUniqueSubarray(a) == 17;
    ok &= sol.maximumUniqueSubarray(b) == 8;
    mt19937 rng(47);
    for (int t = 0; t < 400 && ok; t++) {
        int n = rng() % 12 + 1; vector<int> v(n); for (int& x : v) x = rng() % 6 + 1;
        int br = 0;
        for (int i = 0; i < n; i++) { set<int> s; int sm = 0; for (int j = i; j < n; j++) { if (s.count(v[j])) break; s.insert(v[j]); sm += v[j]; br = max(br, sm); } }
        if (sol.maximumUniqueSubarray(v) != br) ok = false;
    }
    puts(ok ? "OK 1695" : "FAIL 1695");
}
