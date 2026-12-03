// LC 3394 Check if Grid can be Cut into Sections
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // Count how many separate groups the intervals form on one axis.
    // A cut is possible between two groups only where no interval crosses.
    bool threeGroups(vector<pair<int,int>> iv) {
        sort(iv.begin(), iv.end());
        int groups = 0, reach = -1;           // reach = furthest end of the current group
        for (auto &[s, e] : iv) {
            if (s >= reach) groups++;         // nothing covers point s from the left -> new group
            reach = max(reach, e);
        }
        return groups >= 3;                   // 3 groups -> 2 cuts
    }
public:
    bool checkValidCuts(int n, vector<vector<int>>& rectangles) {
        vector<pair<int,int>> xs, ys;
        for (auto &r : rectangles) {
            xs.push_back({r[0], r[2]});
            ys.push_back({r[1], r[3]});
        }
        return threeGroups(xs) || threeGroups(ys);
    }
};
// ---- tests ----
bool brute(int n, vector<vector<int>> &R) {
    for (int axis = 0; axis < 2; axis++)
        for (int c1 = 1; c1 < n; c1++) for (int c2 = c1 + 1; c2 < n; c2++) {
            int cnt[3] = {0, 0, 0}; bool good = true;
            for (auto &r : R) {
                int s = r[axis], e = r[axis + 2];
                if ((s < c1 && c1 < e) || (s < c2 && c2 < e)) { good = false; break; }
                if (e <= c1) cnt[0]++; else if (e <= c2) cnt[1]++; else cnt[2]++;
            }
            if (good && cnt[0] && cnt[1] && cnt[2]) return true;
        }
    return false;
}
int main() {
    bool ok = true;
    { vector<vector<int>> r{{1,0,5,2},{0,2,2,4},{3,2,5,3},{0,4,4,5}}; ok &= Solution().checkValidCuts(5, r) == true; }
    { vector<vector<int>> r{{0,0,1,1},{2,0,3,4},{0,2,2,3},{3,0,4,3}}; ok &= Solution().checkValidCuts(4, r) == true; }
    { vector<vector<int>> r{{0,2,2,4},{1,0,3,2},{2,2,3,4},{3,0,4,2},{3,2,4,4}}; ok &= Solution().checkValidCuts(4, r) == false; }
    mt19937 rng(13);
    int tested = 0;
    for (int it = 0; it < 3000 && tested < 400 && ok; it++) {
        int n = 3 + rng() % 5; vector<vector<int>> R; vector<vector<int>> used(n, vector<int>(n, 0));
        for (int t = 0; t < 30; t++) {
            int x1 = rng() % n, y1 = rng() % n, x2 = x1 + 1 + rng() % (n - x1), y2 = y1 + 1 + rng() % (n - y1);
            bool free = true;
            for (int x = x1; x < x2; x++) for (int y = y1; y < y2; y++) if (used[x][y]) free = false;
            if (!free) continue;
            for (int x = x1; x < x2; x++) for (int y = y1; y < y2; y++) used[x][y] = 1;
            R.push_back({x1, y1, x2, y2});
        }
        if (R.size() < 3) continue;
        tested++;
        if (Solution().checkValidCuts(n, R) != brute(n, R)) { ok = false; cout << "FAIL 3394 case\n"; }
    }
    cout << (ok ? "OK 3394" : "FAIL 3394") << "\n";
}
