// LC 1424 Diagonal Traverse II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> findDiagonalOrder(vector<vector<int>>& nums) {
        vector<vector<int>> diag;                    // diag[d] holds cells with i + j == d
        for (int i = 0; i < (int)nums.size(); i++)
            for (int j = 0; j < (int)nums[i].size(); j++) {
                if (i + j >= (int)diag.size()) diag.resize(i + j + 1);
                diag[i + j].push_back(nums[i][j]);   // pushed top row first
            }
        vector<int> res;
        for (auto& d : diag)                         // each diagonal goes bottom-up
            for (int k = (int)d.size() - 1; k >= 0; k--) res.push_back(d[k]);
        return res;
    }
};
// ---- tests ----
int main() {
    Solution sol; bool ok = true;
    vector<vector<int>> a = {{1,2,3},{4,5,6},{7,8,9}};
    ok &= sol.findDiagonalOrder(a) == vector<int>({1,4,2,7,5,3,8,6,9});
    vector<vector<int>> b = {{1,2,3,4,5},{6,7},{8},{9,10,11},{12,13,14,15,16}};
    ok &= sol.findDiagonalOrder(b) == vector<int>({1,6,2,8,7,3,9,4,12,10,5,13,11,14,15,16});
    mt19937 rng(7);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 6 + 1; vector<vector<int>> g(n); vector<array<int,3>> cells;
        for (int i = 0; i < n; i++) { int m = rng() % 6 + 1; for (int j = 0; j < m; j++) { int v = rng() % 100 + 1; g[i].push_back(v); cells.push_back({i + j, -i, v}); } }
        sort(cells.begin(), cells.end()); vector<int> exp; for (auto& c : cells) exp.push_back(c[2]);
        if (sol.findDiagonalOrder(g) != exp) ok = false;
    }
    puts(ok ? "OK 1424" : "FAIL 1424");
}
