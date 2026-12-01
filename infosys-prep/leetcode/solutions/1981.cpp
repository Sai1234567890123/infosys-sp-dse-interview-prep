// LC 1981 Minimize the Difference Between Target and Chosen Elements
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimizeTheDifference(vector<vector<int>>& mat, int target) {
        const int MAXS = 70 * 70;
        bitset<MAXS + 1> can;                 // can[s]: sum s reachable with the rows so far
        can[0] = 1;
        for (auto& row : mat) {
            bitset<MAXS + 1> nxt;
            for (int v : row) nxt |= can << v;  // pick v from this row
            can = nxt;
        }
        int best = INT_MAX;
        for (int s = 0; s <= MAXS; s++) if (can[s]) best = min(best, abs(s - target));
        return best;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<vector<int>> m{{1,2,3},{4,5,6},{7,8,9}}; ok &= Solution().minimizeTheDifference(m, 13) == 0; }
    { vector<vector<int>> m{{1},{2},{3}}; ok &= Solution().minimizeTheDifference(m, 100) == 94; }
    { vector<vector<int>> m{{1,2,9,8,7}}; ok &= Solution().minimizeTheDifference(m, 6) == 1; }
    mt19937 rng(1981);
    for (int it = 0; it < 300 && ok; it++) {
        int r = 1 + rng() % 4, c = 1 + rng() % 4, t = 1 + rng() % 200;
        vector<vector<int>> m(r, vector<int>(c)); for (auto& row : m) for (auto& x : row) x = 1 + rng() % 70;
        int best = INT_MAX;
        function<void(int,int)> go = [&](int i, int s) { if (i == r) { best = min(best, abs(s - t)); return; } for (int v : m[i]) go(i + 1, s + v); };
        go(0, 0);
        if (Solution().minimizeTheDifference(m, t) != best) { ok = false; cout << "FAIL 1981 brute\n"; }
    }
    cout << (ok ? "OK 1981" : "FAIL 1981") << "\n";
}
