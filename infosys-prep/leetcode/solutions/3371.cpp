// LC 3371 Identify the Largest Outlier in an Array
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int getLargestOutlier(vector<int>& nums) {
        int total = 0;
        unordered_map<int, int> cnt;
        for (int x : nums) { total += x; cnt[x]++; }
        int best = INT_MIN;
        for (int x : nums) {                      // try x as the outlier
            int rest = total - x;                 // = sum element + (sum of specials) = 2 * sumElement
            if (rest % 2 != 0) continue;
            int s = rest / 2;
            // s must exist at a different index than the outlier
            if (cnt.count(s) && (s != x || cnt[s] >= 2)) best = max(best, x);
        }
        return best;
    }
};
// ---- tests ----
int main() {
    Solution sol; bool ok = true;
    vector<int> a = {2,3,5,10}, b = {-2,-1,-3,-6,4}, c = {1,1,1,1,1,5,5};
    ok &= sol.getLargestOutlier(a) == 10;
    ok &= sol.getLargestOutlier(b) == 4;
    ok &= sol.getLargestOutlier(c) == 5;
    mt19937 rng(23);
    int tested = 0;
    for (int t = 0; t < 3000 && ok; t++) {
        int n = rng() % 6 + 3; vector<int> v(n); for (int& x : v) x = int(rng() % 11) - 5;
        int br = INT_MIN, tot = accumulate(v.begin(), v.end(), 0);
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) if (i != j && tot - v[i] - v[j] == v[i]) br = max(br, v[j]);
        if (br == INT_MIN) continue;
        tested++;
        if (sol.getLargestOutlier(v) != br) ok = false;
    }
    puts(ok && tested > 100 ? "OK 3371" : "FAIL 3371");
}
