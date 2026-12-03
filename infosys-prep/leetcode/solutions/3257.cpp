// LC 3257 Maximum Value Sum by Placing Three Rooks II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long maximumValueSum(vector<vector<int>>& board) {
        int m = board.size(), n = board[0].size();
        typedef array<int,3> Cell;                            // (value, row, col)
        // Step 1: each rook can be moved to one of its row's 3 best cells (the others block <= 2 columns).
        vector<vector<Cell>> byCol(n);
        for (int i = 0; i < m; i++) {
            vector<Cell> row;
            for (int j = 0; j < n; j++) row.push_back({board[i][j], i, j});
            partial_sort(row.begin(), row.begin() + 3, row.end(), greater<Cell>());
            for (int k = 0; k < 3; k++) byCol[row[k][2]].push_back(row[k]);
        }
        // Step 2: same argument per column among those cells: keep the 3 best in each column.
        vector<Cell> cand;
        for (auto &col : byCol) {
            sort(col.begin(), col.end(), greater<Cell>());
            for (int k = 0; k < (int)col.size() && k < 3; k++) cand.push_back(col[k]);
        }
        // Step 3: now every cell clashes with at most 4 others, so two rooks block at most 10 candidates;
        // the best answer therefore uses only the 11 largest candidates.
        sort(cand.begin(), cand.end(), greater<Cell>());
        if (cand.size() > 11) cand.resize(11);
        long long best = LLONG_MIN;
        int k = cand.size();
        for (int a = 0; a < k; a++)
            for (int b = a + 1; b < k; b++) {
                if (cand[a][1] == cand[b][1] || cand[a][2] == cand[b][2]) continue;
                for (int c = b + 1; c < k; c++) {
                    if (cand[c][1] == cand[a][1] || cand[c][1] == cand[b][1]) continue;
                    if (cand[c][2] == cand[a][2] || cand[c][2] == cand[b][2]) continue;
                    best = max(best, (long long)cand[a][0] + cand[b][0] + cand[c][0]);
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
    mt19937 rng(36);
    for (int it = 0; it < 600 && ok; it++) {
        int m = 3 + rng() % 6, n = 3 + rng() % 6; vector<vector<int>> g(m, vector<int>(n));
        int range = (it % 3 == 0) ? 3 : 21;                 // many ties sometimes
        for (auto &r : g) for (auto &x : r) x = (int)(rng() % range) - range / 2;
        if (it % 5 == 0) for (auto &r : g) for (auto &x : r) x = (int)(rng() % 2000000001) - 1000000000;
        if (Solution().maximumValueSum(g) != brute(g)) { ok = false; }
    }
    cout << (ok ? "OK 3257" : "FAIL 3257") << "\n";
}
