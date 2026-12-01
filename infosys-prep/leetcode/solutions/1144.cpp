// LC 1144 Decrease Elements To Make Array Zigzag
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int movesToMakeZigzag(vector<int>& nums) {
        int n = nums.size(), cost[2] = {0, 0};
        for (int i = 0; i < n; i++) {
            // try making index i a "valley": it must be below both neighbours
            int left = i > 0 ? nums[i - 1] : INT_MAX;
            int right = i + 1 < n ? nums[i + 1] : INT_MAX;
            int limit = min(left, right) - 1;
            cost[i % 2] += max(0, nums[i] - limit);
        }
        // valleys at odd indices <=> even indices are peaks, and vice versa
        return min(cost[0], cost[1]);
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](vector<int> v, int exp) { int r = Solution().movesToMakeZigzag(v); if (r != exp) { ok = false; printf("FAIL 1144 got %d exp %d\n", r, exp); } };
    chk({1,2,3}, 2); chk({9,6,1,6,2}, 4);
    mt19937 rng(14);
    for (int t = 0; t < 300; t++) {   // brute: try every decreased array (values down to -3)
        int n = rng() % 5 + 1; vector<int> v(n); for (auto &x : v) x = rng() % 4 + 1;
        int best = INT_MAX; vector<int> b(n);
        function<void(int, int)> go = [&](int i, int c) {
            if (i == n) { bool z1 = true, z2 = true;
                for (int j = 0; j + 1 < n; j++) { bool up = b[j] < b[j + 1], dn = b[j] > b[j + 1];
                    if (j % 2 == 0 ? !dn : !up) z1 = false;
                    if (j % 2 == 0 ? !up : !dn) z2 = false; }
                if (z1 || z2) best = min(best, c);
                return; }
            for (int x = v[i]; x >= -3; x--) { b[i] = x; go(i + 1, c + v[i] - x); } };
        go(0, 0); chk(v, best);
    }
    if (ok) puts("OK 1144");
}
