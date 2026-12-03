// LC 3446 Sort Matrix by Diagonals
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<vector<int>> sortMatrix(vector<vector<int>>& grid) {
        int n = grid.size();
        // diagonal d = i - j; d >= 0 is the bottom-left triangle (incl. main diagonal), d < 0 top-right
        for (int d = -(n - 1); d <= n - 1; d++) {
            int i0 = max(d, 0), j0 = i0 - d;          // first cell of this diagonal
            vector<int> v;
            for (int i = i0, j = j0; i < n && j < n; i++, j++) v.push_back(grid[i][j]);
            if (d >= 0) sort(v.rbegin(), v.rend());   // bottom-left: non-increasing
            else        sort(v.begin(), v.end());     // top-right: non-decreasing
            int t = 0;
            for (int i = i0, j = j0; i < n && j < n; i++, j++) grid[i][j] = v[t++];
        }
        return grid;
    }
};
// ---- tests ----
vector<vector<int>> brute(vector<vector<int>> a) {   // bubble swaps along diagonals until stable
    int n = a.size(); bool ch = true;
    while (ch) { ch = false;
        for (int i = 0; i + 1 < n; i++) for (int j = 0; j + 1 < n; j++) {
            bool lower = i >= j;
            if (lower ? a[i][j] < a[i+1][j+1] : a[i][j] > a[i+1][j+1]) { swap(a[i][j], a[i+1][j+1]); ch = true; }
        } }
    return a;
}
int main() {
    bool ok = true;
    { vector<vector<int>> g{{1,7,3},{9,8,2},{4,5,6}}; ok &= Solution().sortMatrix(g) == vector<vector<int>>{{8,2,3},{9,6,7},{4,5,1}}; }
    { vector<vector<int>> g{{0,1},{1,2}}; ok &= Solution().sortMatrix(g) == vector<vector<int>>{{2,1},{1,0}}; }
    { vector<vector<int>> g{{1}}; ok &= Solution().sortMatrix(g) == vector<vector<int>>{{1}}; }
    mt19937 rng(24);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 1 + rng() % 7; vector<vector<int>> g(n, vector<int>(n));
        for (auto& r : g) for (auto& x : r) x = (int)(rng() % 21) - 10;
        auto c = g;
        if (Solution().sortMatrix(c) != brute(g)) ok = false;
    }
    cout << (ok ? "OK 3446" : "FAIL 3446") << "\n";
}
