// LC 2091 Removing Minimum and Maximum From Array
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumDeletions(vector<int>& nums) {
        int n = nums.size();
        int a = min_element(nums.begin(), nums.end()) - nums.begin();
        int b = max_element(nums.begin(), nums.end()) - nums.begin();
        if (a > b) swap(a, b);                       // a = left index, b = right index
        return min({b + 1,                           // all from the front
                    n - a,                           // all from the back
                    (a + 1) + (n - b)});             // front up to a, back up to b
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](vector<int> v, int exp) { int r = Solution().minimumDeletions(v); if (r != exp) { ok = false; printf("FAIL 2091 got %d exp %d\n", r, exp); } };
    chk({2,10,7,5,4,1,8,6}, 5); chk({0,-4,19,1,8,-2,-3,5}, 3); chk({101}, 1);
    mt19937 rng(3);
    for (int t = 0; t < 300; t++) {
        int n = rng() % 8 + 1; vector<int> v(n); iota(v.begin(), v.end(), -3); shuffle(v.begin(), v.end(), rng);
        int mn = min_element(v.begin(), v.end()) - v.begin(), mx = max_element(v.begin(), v.end()) - v.begin(), best = INT_MAX;
        for (int f = 0; f <= n; f++) for (int b = 0; f + b <= n; b++) {   // remove f from front, b from back
            auto gone = [&](int i) { return i < f || i >= n - b; };
            if (gone(mn) && gone(mx)) best = min(best, f + b);
        }
        chk(v, best);
    }
    if (ok) puts("OK 2091");
}
