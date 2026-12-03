// LC 2849 Determine if a Cell Is Reachable at a Given Time
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool isReachableAtTime(int sx, int sy, int fx, int fy, int t) {
        // with 8-direction moves the fewest steps is the Chebyshev distance
        int d = max(abs(sx - fx), abs(sy - fy));
        if (d == 0) return t != 1;   // must move every second: after exactly 1 step you cannot be back home
        return t >= d;               // extra time can always be wasted by detours (any length >= 2 or a sideways step)
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    ok &= Solution().isReachableAtTime(2, 4, 7, 7, 6) == true;
    ok &= Solution().isReachableAtTime(3, 1, 7, 3, 3) == false;
    // brute: set of cells reachable after exactly t steps from (10,10)
    set<pair<int, int>> cur{{10, 10}};
    for (int t = 0; t <= 7 && ok; t++) {
        for (int fx = 4; fx <= 16; fx++) for (int fy = 4; fy <= 16; fy++)
            if (Solution().isReachableAtTime(10, 10, fx, fy, t) != (bool)cur.count({fx, fy})) ok = false;
        set<pair<int, int>> nxt;
        for (auto [x, y] : cur) for (int dx = -1; dx <= 1; dx++) for (int dy = -1; dy <= 1; dy++) if (dx || dy) nxt.insert({x + dx, y + dy});
        cur = nxt;
    }
    cout << (ok ? "OK 2849" : "FAIL 2849") << "\n";
}
