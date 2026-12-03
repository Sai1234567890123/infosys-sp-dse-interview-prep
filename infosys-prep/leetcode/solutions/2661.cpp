// LC 2661 First Completely Painted Row or Column
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int firstCompleteIndex(vector<int>& arr, vector<vector<int>>& mat) {
        int m = mat.size(), n = mat[0].size();
        vector<pair<int,int>> pos(m * n + 1);           // value -> (row, col)
        for (int r = 0; r < m; r++)
            for (int c = 0; c < n; c++) pos[mat[r][c]] = {r, c};
        vector<int> rowCnt(m, 0), colCnt(n, 0);         // painted cells per row / column
        for (int i = 0; i < (int)arr.size(); i++) {
            auto [r, c] = pos[arr[i]];
            rowCnt[r]++; colCnt[c]++;
            if (rowCnt[r] == n || colCnt[c] == m) return i;  // row full (n cells) or column full (m cells)
        }
        return -1;
    }
};
// ---- tests ----
int brute(const vector<int>& arr, const vector<vector<int>>& mat) {
    int m = mat.size(), n = mat[0].size(); set<int> painted;
    for (int i = 0; i < (int)arr.size(); i++) {
        painted.insert(arr[i]);
        for (int r = 0; r < m; r++) { bool f = true; for (int c = 0; c < n; c++) f &= painted.count(mat[r][c]) > 0; if (f) return i; }
        for (int c = 0; c < n; c++) { bool f = true; for (int r = 0; r < m; r++) f &= painted.count(mat[r][c]) > 0; if (f) return i; }
    }
    return -1;
}
int main() {
    bool ok = true;
    auto chk = [&](vector<int> arr, vector<vector<int>> mat, int exp) {
        int got = Solution().firstCompleteIndex(arr, mat);
        if (got != exp) { ok = false; cout << "FAIL 2661 got " << got << " exp " << exp << "\n"; }
    };
    chk({1,3,4,2}, {{1,4},{2,3}}, 2);
    chk({2,8,7,4,1,3,5,6,9}, {{3,2,5},{1,4,6},{8,7,9}}, 3);
    mt19937 rng(47);
    for (int it = 0; it < 500; it++) {
        int m = 1 + rng() % 4, n = 1 + rng() % 4;
        vector<int> vals(m * n); iota(vals.begin(), vals.end(), 1);
        vector<int> arr = vals; shuffle(arr.begin(), arr.end(), rng); shuffle(vals.begin(), vals.end(), rng);
        vector<vector<int>> mat(m, vector<int>(n));
        for (int r = 0; r < m; r++) for (int c = 0; c < n; c++) mat[r][c] = vals[r * n + c];
        chk(arr, mat, brute(arr, mat));
    }
    cout << (ok ? "OK 2661" : "FAIL 2661") << "\n";
}
