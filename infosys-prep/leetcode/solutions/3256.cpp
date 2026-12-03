// LC 3256 Maximum Value Sum by Placing Three Rooks I
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long maximumValueSum(vector<vector<int>>& board) {
        int m = board.size(), n = board[0].size();
        // In any row, the rook can always use one of that row's 3 best cells:
        // the other two rooks block at most 2 columns.
        vector<vector<pair<int,int>>> top(m);                  // (value, column), best 3 per row
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) top[i].push_back({board[i][j], j});
            partial_sort(top[i].begin(), top[i].begin() + 3, top[i].end(), greater<pair<int,int>>());
            top[i].resize(3);
        }
        long long best = LLONG_MIN;
        for (int a = 0; a < m; a++)                            // choose the three rows
            for (int b = a + 1; b < m; b++)
                for (int c = b + 1; c < m; c++)
                    for (auto &x : top[a])
                        for (auto &y : top[b]) {
                            if (y.second == x.second) continue;
                            for (auto &z : top[c]) {
                                if (z.second == x.second || z.second == y.second) continue;   // distinct columns
                                best = max(best, (long long)x.first + y.first + z.first);
                            }
                        }
        return best;
    }
};
// ---- tests ----
long long brute(vector<vector<int>>& g) {
    int m = g.size(), n = g[0].size(); long long best = LLONG_MIN;
    for (int a = 0; a < m; a++) for (int b = a + 1; b < m; b++) for (int c = b + 1; c < m; c++)
        for (int x = 0; x < n; x++) for (int y = 0; y < n; y++) for (int z = 0; z < n; z++)
            if (x != y && y != z && x != z) best = max(best, (long long)g[a][x] + g[b][y] + g[c][z]);
    return best;
}
int main() {
    bool ok = true;
    vector<vector<int>> a{{-3,1,1,1},{-3,1,-3,1},{-3,2,1,1}}, b{{1,2,3},{4,5,6},{7,8,9}}, c{{1,1,1},{1,1,1},{1,1,1}};
    ok &= Solution().maximumValueSum(a) == 4;
    ok &= Solution().maximumValueSum(b) == 15;
    ok &= Solution().maximumValueSum(c) == 3;
    mt19937 rng(24);
    for (int it = 0; it < 400 && ok; it++) {
        int m = 3 + rng() % 4, n = 3 + rng() % 4; vector<vector<int>> g(m, vector<int>(n));
        for (auto &r : g) for (auto &x : r) x = (int)(rng() % 21) - 10;
        if (rng() % 4 == 0) for (auto &r : g) for (auto &x : r) x = (int)(rng() % 2000000001) - 1000000000;
        if (Solution().maximumValueSum(g) != brute(g)) ok = false;
    }
    cout << (ok ? "OK 3256" : "FAIL 3256") << "\n";
}
