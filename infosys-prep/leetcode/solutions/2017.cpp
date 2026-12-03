// LC 2017 Grid Game
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long gridGame(vector<vector<int>>& grid) {
        int n = grid[0].size();
        long long top = 0, bottom = 0;
        for (int c = 0; c < n; c++) top += grid[0][c];   // top = sum of top row right of the turn column
        long long best = LLONG_MAX;
        for (int c = 0; c < n; c++) {                    // robot 1 goes down at column c
            top -= grid[0][c];                           // top row cells c+1..n-1 remain
            // robot 2 can only take the rest of the top row OR the start of the bottom row
            best = min(best, max(top, bottom));
            bottom += grid[1][c];                        // bottom row cells 0..c
        }
        return best;
    }
};
// ---- tests ----
long long brute(vector<vector<int>> g) {
    int n = g[0].size(); long long res = LLONG_MAX;
    for (int c = 0; c < n; c++) {
        auto h = g;
        for (int x = 0; x <= c; x++) h[0][x] = 0;
        for (int x = c; x < n; x++) h[1][x] = 0;
        long long b2 = 0;
        for (int d = 0; d < n; d++) {   // robot 2 turns at d
            long long s = 0;
            for (int x = 0; x <= d; x++) s += h[0][x];
            for (int x = d; x < n; x++) s += h[1][x];
            b2 = max(b2, s);
        }
        res = min(res, b2);
    }
    return res;
}
int main() {
    bool ok = true;
    { vector<vector<int>> g{{2,5,4},{1,5,1}}; ok &= Solution().gridGame(g) == 4; }
    { vector<vector<int>> g{{3,3,1},{8,5,2}}; ok &= Solution().gridGame(g) == 4; }
    { vector<vector<int>> g{{1,3,1,15},{1,3,3,1}}; ok &= Solution().gridGame(g) == 7; }
    mt19937 rng(3);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 8;
        vector<vector<int>> g(2, vector<int>(n));
        for (auto &r : g) for (auto &x : r) x = 1 + rng() % 20;
        if (Solution().gridGame(g) != brute(g)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 2017" : "FAIL 2017") << "\n";
}
