// LC 55 Jump Game
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool canJump(vector<int>& nums) {
        int reach = 0;                             // farthest index reachable so far
        for (int i = 0; i < (int)nums.size(); i++) {
            if (i > reach) return false;           // stuck: index i cannot be reached
            reach = max(reach, i + nums[i]);
        }
        return true;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](vector<int> v, bool exp) { bool r = Solution().canJump(v); if (r != exp) { ok = false; printf("FAIL 55 got %d exp %d\n", r, exp); } };
    chk({2,3,1,1,4}, true); chk({3,2,1,0,4}, false);
    mt19937 rng(11);
    for (int t = 0; t < 300; t++) {   // brute: reachability DP
        int n = rng() % 8 + 1; vector<int> v(n); for (auto &x : v) x = rng() % 3;
        vector<char> can(n, 0); can[0] = 1;
        for (int i = 0; i < n; i++) if (can[i]) for (int j = i + 1; j <= min(n - 1, i + v[i]); j++) can[j] = 1;
        chk(v, can[n - 1]);
    }
    if (ok) puts("OK 55");
}
