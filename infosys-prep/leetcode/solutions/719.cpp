// LC 719 Find K-th Smallest Pair Distance
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int smallestDistancePair(vector<int>& nums, int k) {
        sort(nums.begin(), nums.end());
        int n = nums.size(), lo = 0, hi = nums.back() - nums[0];
        while (lo < hi) {                                   // smallest d with count(<= d) >= k
            int mid = (lo + hi) / 2;
            long long cnt = 0;
            for (int i = 0, j = 0; j < n; j++) {            // window [i, j] has all distances <= mid
                while (nums[j] - nums[i] > mid) i++;
                cnt += j - i;                               // pairs (i..j-1, j)
            }
            if (cnt >= k) hi = mid; else lo = mid + 1;
        }
        return lo;
    }
};
// ---- tests ----
int main() {
    Solution sol; bool ok = true;
    vector<int> a = {1,3,1}, b = {1,1,1}, c = {1,6,1};
    ok &= sol.smallestDistancePair(a, 1) == 0;
    ok &= sol.smallestDistancePair(b, 2) == 0;
    ok &= sol.smallestDistancePair(c, 3) == 5;
    mt19937 rng(719);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 10 + 2; vector<int> v(n); for (int& x : v) x = rng() % 30;
        vector<int> d; for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) d.push_back(abs(v[i] - v[j]));
        sort(d.begin(), d.end()); int k = rng() % d.size() + 1;
        if (sol.smallestDistancePair(v, k) != d[k - 1]) ok = false;
    }
    puts(ok ? "OK 719" : "FAIL 719");
}
