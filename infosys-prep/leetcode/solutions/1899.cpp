// LC 1899 Merge Triplets to Form Target Triplet
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool mergeTriplets(vector<vector<int>>& triplets, vector<int>& target) {
        bool got[3] = {false, false, false};
        for (auto &t : triplets) {
            // a triplet with any value above target can never be used (max only grows)
            if (t[0] > target[0] || t[1] > target[1] || t[2] > target[2]) continue;
            for (int k = 0; k < 3; k++) if (t[k] == target[k]) got[k] = true;
        }
        return got[0] && got[1] && got[2];
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](vector<vector<int>> v, vector<int> tg, bool exp) { bool r = Solution().mergeTriplets(v, tg); if (r != exp) { ok = false; printf("FAIL 1899 got %d exp %d\n", r, exp); } };
    chk({{2,5,3},{1,8,4},{1,7,5}}, {2,7,5}, true); chk({{3,4,5},{4,5,6}}, {3,2,5}, false); chk({{2,5,3},{2,3,4},{1,2,5},{5,2,3}}, {5,5,5}, true);
    mt19937 rng(22);
    for (int t = 0; t < 400; t++) {   // brute: max of every subset must equal target
        int n = rng() % 6 + 1; vector<vector<int>> v(n, vector<int>(3)); for (auto &x : v) for (auto &y : x) y = rng() % 4 + 1;
        vector<int> tg(3); for (auto &y : tg) y = rng() % 4 + 1;
        bool e = false;
        for (int m = 1; m < (1 << n); m++) { vector<int> mx(3, 0); for (int i = 0; i < n; i++) if (m >> i & 1) for (int k = 0; k < 3; k++) mx[k] = max(mx[k], v[i][k]); if (mx == tg) e = true; }
        chk(v, tg, e);
    }
    if (ok) puts("OK 1899");
}
