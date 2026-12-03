// LC 1386 Cinema Seat Allocation
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxNumberOfFamilies(int n, vector<vector<int>>& reservedSeats) {
        unordered_map<int, int> taken;            // row -> bitmask of reserved seats
        for (auto& r : reservedSeats) taken[r[0]] |= 1 << r[1];
        const int LEFT = 0b0000111100, MID = 0b0011110000, RIGHT = 0b1111000000;   // seats 2-5, 4-7, 6-9
        int ans = 2 * (n - (int)taken.size());   // untouched rows always fit 2 groups
        for (auto& [row, mask] : taken) {
            bool l = !(mask & LEFT), r = !(mask & RIGHT);
            if (l && r) ans += 2;
            else if (l || r || !(mask & MID)) ans += 1;   // otherwise try the middle block
        }
        return ans;
    }
};
// ---- tests ----
int brute(int n, const vector<vector<int>>& rs) {
    int tot = 0;
    for (int row = 1; row <= n; row++) {
        vector<int> seat(11, 0); for (auto& r : rs) if (r[0] == row) seat[r[1]] = 1;
        int starts[3] = {2, 4, 6}, best = 0;
        for (int m = 0; m < 8; m++) {              // try every set of the 3 legal blocks
            vector<int> used = seat; bool good = true; int c = 0;
            for (int b = 0; b < 3; b++) if (m >> b & 1) {
                for (int s = starts[b]; s < starts[b] + 4; s++) { if (used[s]) good = false; used[s] = 1; }
                c++;
            }
            if (good) best = max(best, c);
        }
        tot += best;
    }
    return tot;
}
int main() {
    bool ok = true;
    { vector<vector<int>> r{{1,2},{1,3},{1,8},{2,6},{3,1},{3,10}}; ok &= Solution().maxNumberOfFamilies(3, r) == 4; }
    { vector<vector<int>> r{{2,1},{1,8},{2,6}}; ok &= Solution().maxNumberOfFamilies(2, r) == 2; }
    { vector<vector<int>> r{{4,3},{1,4},{4,6},{1,7}}; ok &= Solution().maxNumberOfFamilies(4, r) == 4; }
    { vector<vector<int>> r{{1,1}}; ok &= Solution().maxNumberOfFamilies(1000000000, r) == 2 * 1000000000 - 0; }   // big n: no per-row loop
    mt19937 rng(15);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 5; set<pair<int,int>> st; int k = 1 + rng() % 12;
        for (int i = 0; i < k; i++) st.insert({1 + (int)(rng() % n), 1 + (int)(rng() % 10)});
        vector<vector<int>> r; for (auto& p : st) r.push_back({p.first, p.second});
        if (Solution().maxNumberOfFamilies(n, r) != brute(n, r)) ok = false;
    }
    cout << (ok ? "OK 1386" : "FAIL 1386") << "\n";
}
