// LC 1632 Rank Transform of a Matrix
#include <bits/stdc++.h>
using namespace std;
class Solution {
    vector<int> par;
    int find(int x) { while (par[x] != x) x = par[x] = par[par[x]]; return x; }
public:
    vector<vector<int>> matrixRankTransform(vector<vector<int>>& matrix) {
        int m = matrix.size(), n = matrix[0].size();
        map<int, vector<pair<int, int>>> groups;          // value -> its cells, in increasing value order
        for (int r = 0; r < m; r++) for (int c = 0; c < n; c++) groups[matrix[r][c]].push_back({r, c});
        vector<int> rowMax(m, 0), colMax(n, 0);           // highest rank used so far in each row / column
        vector<vector<int>> ans(m, vector<int>(n));
        par.resize(m + n);
        for (auto& [val, cells] : groups) {
            // equal values in the same row or column must share a rank: union row r with column c
            for (auto [r, c] : cells) { par[r] = r; par[m + c] = m + c; }
            for (auto [r, c] : cells) { int a = find(r), b = find(m + c); if (a != b) par[a] = b; }
            unordered_map<int, int> rank;                 // component -> its rank
            for (auto [r, c] : cells) {
                int g = find(r);
                rank[g] = max(rank[g], max(rowMax[r], colMax[c]) + 1);   // above everything smaller it sees
            }
            for (auto [r, c] : cells) {
                int k = rank[find(r)];
                ans[r][c] = k; rowMax[r] = k; colMax[c] = k;
            }
        }
        return ans;
    }
};
// ---- tests ----
vector<vector<int>> brute(vector<vector<int>>& a) {   // least fixpoint of the rank rules
    int m = a.size(), n = a[0].size(); vector<vector<int>> r(m, vector<int>(n, 1));
    bool ch = true;
    while (ch) { ch = false;
        for (int i = 0; i < m; i++) for (int j = 0; j < n; j++) {
            int need = r[i][j];
            for (int k = 0; k < n; k++) { if (a[i][k] < a[i][j]) need = max(need, r[i][k] + 1); if (a[i][k] == a[i][j]) need = max(need, r[i][k]); }
            for (int k = 0; k < m; k++) { if (a[k][j] < a[i][j]) need = max(need, r[k][j] + 1); if (a[k][j] == a[i][j]) need = max(need, r[k][j]); }
            if (need != r[i][j]) { r[i][j] = need; ch = true; }
        } }
    return r;
}
int main() {
    bool ok = true;
    { vector<vector<int>> a{{1,2},{3,4}}; ok &= Solution().matrixRankTransform(a) == vector<vector<int>>({{1,2},{2,3}}); }
    { vector<vector<int>> a{{7,7},{7,7}}; ok &= Solution().matrixRankTransform(a) == vector<vector<int>>({{1,1},{1,1}}); }
    { vector<vector<int>> a{{20,-21,14},{-19,4,19},{22,-47,24},{-19,4,19}}; ok &= Solution().matrixRankTransform(a) == vector<vector<int>>({{4,2,3},{1,3,4},{5,1,6},{1,3,4}}); }
    if (!ok) { cout << "FAIL 1632 examples\n"; return 0; }
    mt19937 rng(71);
    for (int it = 0; it < 500; it++) {
        int m = 1 + rng() % 5, n = 1 + rng() % 5; vector<vector<int>> a(m, vector<int>(n)); for (auto &row : a) for (auto &x : row) x = (int)(rng() % 7) - 3;
        if (Solution().matrixRankTransform(a) != brute(a)) { cout << "FAIL 1632 brute\n"; return 0; }
    }
    cout << "OK 1632\n";
}
