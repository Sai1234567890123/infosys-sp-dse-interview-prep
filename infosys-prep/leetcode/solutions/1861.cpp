// LC 1861 Rotating the Box
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<vector<char>> rotateTheBox(vector<vector<char>>& boxGrid) {
        int m = boxGrid.size(), n = boxGrid[0].size();
        // after a clockwise turn, "down" is the old "right": let stones slide right in each row first
        for (auto& row : boxGrid) {
            int empty = n - 1;                           // rightmost free cell a stone can slide into
            for (int j = n - 1; j >= 0; j--) {
                if (row[j] == '*') empty = j - 1;        // obstacle: stones left of it stop before it
                else if (row[j] == '#') {
                    row[j] = '.';
                    row[empty] = '#';
                    empty--;
                }
            }
        }
        // rotate clockwise: old (i, j) goes to new (j, m-1-i)
        vector<vector<char>> res(n, vector<char>(m));
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++) res[j][m - 1 - i] = boxGrid[i][j];
        return res;
    }
};
// ---- tests ----
// brute: rotate first, then let stones fall one cell at a time until nothing moves
vector<vector<char>> brute(vector<vector<char>> b) {
    int m = b.size(), n = b[0].size(); vector<vector<char>> r(n, vector<char>(m));
    for (int i = 0; i < m; i++) for (int j = 0; j < n; j++) r[j][m - 1 - i] = b[i][j];
    bool moved = true;
    while (moved) { moved = false;
        for (int i = n - 2; i >= 0; i--) for (int j = 0; j < m; j++) if (r[i][j] == '#' && r[i + 1][j] == '.') { r[i + 1][j] = '#'; r[i][j] = '.'; moved = true; } }
    return r;
}
int main() {
    bool ok = true;
    auto check = [&](vector<vector<char>> b, vector<vector<char>> exp, const char* name) {
        if (Solution().rotateTheBox(b) != exp) { ok = false; cout << name << " failed\n"; }
    };
    check({{'#','.','#'}}, {{'.'},{'#'},{'#'}}, "ex1");
    check({{'#','.','*','.'},{'#','#','*','.'}}, {{'#','.'},{'#','#'},{'*','*'},{'.','.'}}, "ex2");
    check({{'#','#','*','.','*','.'},{'#','#','#','*','.','.'},{'#','#','#','.','#','.'}},
          {{'.','#','#'},{'.','#','#'},{'#','#','*'},{'#','*','.'},{'#','.','*'},{'#','.','.'}}, "ex3");
    mt19937 rng(1861);
    for (int it = 0; it < 500 && ok; it++) {
        int m = 1 + rng() % 5, n = 1 + rng() % 7; vector<vector<char>> b(m, vector<char>(n));
        for (auto& r : b) for (auto& c : r) c = ".#*"[rng() % 3];
        check(b, brute(b), "brute");
    }
    cout << (ok ? "OK 1861" : "FAIL 1861") << "\n";
}
