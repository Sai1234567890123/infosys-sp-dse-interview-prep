// LC 1222 Queens That Can Attack the King
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<vector<int>> queensAttacktheKing(vector<vector<int>>& queens, vector<int>& king) {
        bool q[8][8] = {};
        for (auto &p : queens) q[p[0]][p[1]] = true;
        vector<vector<int>> res;
        for (int dx = -1; dx <= 1; dx++)
            for (int dy = -1; dy <= 1; dy++) {
                if (dx == 0 && dy == 0) continue;
                // walk outward from the king; the first queen met attacks, it blocks the rest
                for (int x = king[0] + dx, y = king[1] + dy; x >= 0 && x < 8 && y >= 0 && y < 8; x += dx, y += dy)
                    if (q[x][y]) { res.push_back({x, y}); break; }
            }
        return res;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto same = [](vector<vector<int>> a, vector<vector<int>> b) { sort(a.begin(), a.end()); sort(b.begin(), b.end()); return a == b; };
    { vector<vector<int>> q{{0,1},{1,0},{4,0},{0,4},{3,3},{2,4}}; vector<int> k{0,0};
      ok &= same(Solution().queensAttacktheKing(q, k), {{0,1},{1,0},{3,3}}); }
    { vector<vector<int>> q{{0,0},{1,1},{2,2},{3,4},{3,5},{4,4},{4,5}}; vector<int> k{3,3};
      ok &= same(Solution().queensAttacktheKing(q, k), {{2,2},{3,4},{4,4}}); }
    cout << (ok ? "OK 1222" : "FAIL 1222") << "\n";
}
