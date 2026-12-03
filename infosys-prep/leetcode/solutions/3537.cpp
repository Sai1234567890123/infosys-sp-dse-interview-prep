// LC 3537 Fill a Special Grid
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // fill the size x size square at (r, c) with values start .. start + size*size - 1
    void fill(vector<vector<int>>& g, int r, int c, int size, int start) {
        if (size == 1) { g[r][c] = start; return; }
        int h = size / 2, q = h * h;               // each quadrant holds q values
        fill(g, r, c + h, h, start);               // top-right: smallest block
        fill(g, r + h, c + h, h, start + q);       // bottom-right
        fill(g, r + h, c, h, start + 2 * q);       // bottom-left
        fill(g, r, c, h, start + 3 * q);           // top-left: largest block
    }
public:
    vector<vector<int>> specialGrid(int n) {
        int size = 1 << n;
        vector<vector<int>> g(size, vector<int>(size));
        fill(g, 0, 0, size, 0);
        return g;
    }
};
// ---- tests ----
bool special(const vector<vector<int>>& g, int r, int c, int s) {   // checks the definition directly
    if (s == 1) return true;
    int h = s / 2;
    auto mn = [&](int rr, int cc) { int v = INT_MAX; for (int i = rr; i < rr + h; i++) for (int j = cc; j < cc + h; j++) v = min(v, g[i][j]); return v; };
    auto mx = [&](int rr, int cc) { int v = INT_MIN; for (int i = rr; i < rr + h; i++) for (int j = cc; j < cc + h; j++) v = max(v, g[i][j]); return v; };
    if (!(mx(r, c + h) < mn(r + h, c + h) && mx(r + h, c + h) < mn(r + h, c) && mx(r + h, c) < mn(r, c))) return false;
    return special(g, r, c, h) && special(g, r, c + h, h) && special(g, r + h, c, h) && special(g, r + h, c + h, h);
}
int main() {
    bool ok = true;
    if (Solution().specialGrid(0) != vector<vector<int>>{{0}}) ok = false;
    if (Solution().specialGrid(1) != vector<vector<int>>{{3,0},{2,1}}) ok = false;
    if (Solution().specialGrid(2) != vector<vector<int>>{{15,12,3,0},{14,13,2,1},{11,8,7,4},{10,9,6,5}}) ok = false;
    for (int n = 0; n <= 5 && ok; n++) {
        auto g = Solution().specialGrid(n); int s = 1 << n;
        vector<int> all; for (auto &r : g) for (int x : r) all.push_back(x); sort(all.begin(), all.end());
        for (int i = 0; i < s * s; i++) if (all[i] != i) ok = false;
        if (!special(g, 0, 0, s)) ok = false;
    }
    cout << (ok ? "OK 3537" : "FAIL 3537") << "\n";
}
