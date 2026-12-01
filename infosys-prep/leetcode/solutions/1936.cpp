// LC 1936 Add Minimum Number of Rungs
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int addRungs(vector<int>& rungs, int dist) {
        int prev = 0, added = 0;
        for (int r : rungs) {
            added += (r - prev - 1) / dist;   // rungs needed to cover a gap of (r - prev)
            prev = r;
        }
        return added;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](vector<int> v, int d, int exp) { int r = Solution().addRungs(v, d); if (r != exp) { ok = false; printf("FAIL 1936 got %d exp %d\n", r, exp); } };
    chk({1,3,5,10}, 2, 2); chk({3,6,8,10}, 3, 0); chk({3,4,6,7}, 2, 1);
    mt19937 rng(2);
    for (int t = 0; t < 300; t++) {
        int n = rng() % 6 + 1, d = rng() % 5 + 1; set<int> s; while ((int)s.size() < n) s.insert(rng() % 30 + 1);
        vector<int> v(s.begin(), s.end());
        int cur = 0, cnt = 0;  // brute: climb step by step, add a rung at cur+dist when stuck
        for (int r : v) { while (r - cur > d) { cur += d; cnt++; } cur = r; }
        chk(v, d, cnt);
    }
    if (ok) puts("OK 1936");
}
