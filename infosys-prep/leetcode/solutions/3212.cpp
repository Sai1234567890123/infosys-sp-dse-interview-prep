// LC 3212 Count Submatrices With Equal Frequency of X and Y
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int numberOfSubmatrices(vector<vector<char>>& grid) {
        int m = grid.size(), n = grid[0].size(), ans = 0;
        // the submatrix must contain grid[0][0], so it is the prefix rectangle (0,0)..(i,j)
        // track (#X - #Y) and #X of that rectangle with 2D prefix sums kept one row at a time
        vector<int> rectDiff(n, 0), rectX(n, 0);     // values for rectangle (0,0)..(i-1,j) before row i
        for (int i = 0; i < m; i++) {
            int rowDiff = 0, rowX = 0;               // running sums along row i
            for (int j = 0; j < n; j++) {
                rowDiff += (grid[i][j] == 'X') - (grid[i][j] == 'Y');
                rowX += (grid[i][j] == 'X');
                rectDiff[j] += rowDiff;             // now = diff of rectangle (0,0)..(i,j)
                rectX[j] += rowX;
                if (rectDiff[j] == 0 && rectX[j] > 0) ans++;
            }
        }
        return ans;
    }
};
// ---- tests ----
int brute(vector<vector<char>>& g) {
    int m = g.size(), n = g[0].size(), ans = 0;
    for (int i = 0; i < m; i++) for (int j = 0; j < n; j++) {
        int x = 0, y = 0;
        for (int a = 0; a <= i; a++) for (int b = 0; b <= j; b++) { x += g[a][b] == 'X'; y += g[a][b] == 'Y'; }
        if (x == y && x > 0) ans++;
    }
    return ans;
}
int main() {
    bool ok = true;
    vector<vector<vector<char>>> in = {{{'X','Y','.'},{'Y','.','.'}}, {{'X','X'},{'X','Y'}}, {{'.','.'},{'.','.'}}};
    vector<int> out = {3, 0, 0};
    for (int i = 0; i < 3; i++) if (Solution().numberOfSubmatrices(in[i]) != out[i]) { ok = false; cout << "FAIL 3212 ex" << i + 1 << "\n"; }
    mt19937 rng(15);
    const char* ch = "XY.";
    for (int t = 0; t < 300 && ok; t++) {
        int m = rng() % 6 + 1, n = rng() % 6 + 1; vector<vector<char>> g(m, vector<char>(n));
        for (auto& row : g) for (auto& c : row) c = ch[rng() % 3];
        if (Solution().numberOfSubmatrices(g) != brute(g)) { ok = false; cout << "FAIL 3212 brute\n"; }
    }
    if (ok) cout << "OK 3212\n";
}
