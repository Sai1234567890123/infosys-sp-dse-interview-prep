// LC 2718 Sum of Matrix After Queries
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long matrixSumQueries(int n, vector<vector<int>>& queries) {
        // Go backwards: the last write to a cell is the one that survives.
        vector<bool> rowDone(n, false), colDone(n, false);
        long long rowsLeft = n, colsLeft = n, sum = 0;
        for (int i = (int)queries.size() - 1; i >= 0; i--) {
            int type = queries[i][0], idx = queries[i][1], val = queries[i][2];
            if (type == 0 && !rowDone[idx]) {          // row fills every column not yet fixed by a later query
                rowDone[idx] = true; rowsLeft--; sum += (long long)val * colsLeft;
            } else if (type == 1 && !colDone[idx]) {
                colDone[idx] = true; colsLeft--; sum += (long long)val * rowsLeft;
            }
        }
        return sum;
    }
};
// ---- tests ----
int main() {
    bool ok = true; Solution s;
    { vector<vector<int>> q{{0,0,1},{1,2,2},{0,2,3},{1,0,4}}; if (s.matrixSumQueries(3, q) != 23) ok = false; }
    { vector<vector<int>> q{{0,0,4},{0,1,2},{1,0,1},{0,2,3},{1,2,1}}; if (s.matrixSumQueries(3, q) != 17) ok = false; }
    mt19937 rng(12);
    for (int t = 0; t < 500 && ok; t++) {
        int n = rng() % 5 + 1, m = rng() % 10 + 1; vector<vector<int>> q(m); vector<vector<long long>> g(n, vector<long long>(n, 0));
        for (auto &x : q) { x = {(int)(rng() % 2), (int)(rng() % n), (int)(rng() % 10)}; for (int j = 0; j < n; j++) { if (x[0] == 0) g[x[1]][j] = x[2]; else g[j][x[1]] = x[2]; } }
        long long e = 0; for (auto &r : g) for (auto v : r) e += v;
        if (s.matrixSumQueries(n, q) != e) ok = false;
    }
    puts(ok ? "OK 2718" : "FAIL 2718");
}
