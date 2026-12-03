// LC 2971 Find Polygon With the Largest Perimeter
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long largestPerimeter(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        long long total = 0;
        for (int x : nums) total += x;
        // try the largest side first; with it fixed, using all smaller sides is best
        for (int i = (int)nums.size() - 1; i >= 2; i--) {
            long long rest = total - nums[i];       // sum of nums[0..i-1]
            if (rest > nums[i]) return total;       // polygon with i+1 sides
            total = rest;                           // drop nums[i] and try the next one
        }
        return -1;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](vector<int> v, long long exp) { long long r = Solution().largestPerimeter(v); if (r != exp) { ok = false; printf("FAIL 2971 got %lld exp %lld\n", r, exp); } };
    chk({5,5,5}, 15); chk({1,12,1,2,5,50,3}, 12); chk({5,5,50}, -1);
    chk({1000000000,1000000000,1000000000}, 3000000000LL);
    mt19937 rng(25);
    for (int t = 0; t < 400; t++) {
        int n = rng() % 8 + 3; vector<int> v(n); for (auto& x : v) x = rng() % 30 + 1;
        long long b = -1;
        for (int m = 0; m < (1 << n); m++) { if (__builtin_popcount(m) < 3) continue; long long s = 0; int mx = 0;
            for (int i = 0; i < n; i++) if (m >> i & 1) { s += v[i]; mx = max(mx, v[i]); }
            if (s - mx > mx) b = max(b, s); }
        chk(v, b);
    }
    if (ok) puts("OK 2971");
}
