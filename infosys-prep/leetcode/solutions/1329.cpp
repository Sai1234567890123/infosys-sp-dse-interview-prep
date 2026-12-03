// LC 1329 Sort the Matrix Diagonally
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<vector<int>> diagonalSort(vector<vector<int>>& mat) {
        int m = mat.size(), n = mat[0].size();
        unordered_map<int, vector<int>> diag;   // key i - j is constant along a down-right diagonal
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++) diag[i - j].push_back(mat[i][j]);
        for (auto& [key, v] : diag) sort(v.rbegin(), v.rend());   // descending, so pop_back gives the smallest
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++) {               // walk each diagonal top-left to bottom-right
                auto& v = diag[i - j];
                mat[i][j] = v.back();
                v.pop_back();
            }
        return mat;
    }
};
// ---- tests ----
vector<vector<int>> brute(vector<vector<int>> a) {   // bubble sort along diagonals until stable
    int m = a.size(), n = a[0].size(); bool ch = true;
    while (ch) { ch = false;
        for (int i = 0; i + 1 < m; i++) for (int j = 0; j + 1 < n; j++) if (a[i][j] > a[i+1][j+1]) { swap(a[i][j], a[i+1][j+1]); ch = true; } }
    return a;
}
int main() {
    bool ok = true;
    { vector<vector<int>> g{{3,3,1,1},{2,2,1,2},{1,1,1,2}}; ok &= Solution().diagonalSort(g) == vector<vector<int>>{{1,1,1,1},{1,2,2,2},{1,2,3,3}}; }
    { vector<vector<int>> g{{11,25,66,1,69,7},{23,55,17,45,15,52},{75,31,36,44,58,8},{22,27,33,25,68,4},{84,28,14,11,5,50}};
      ok &= Solution().diagonalSort(g) == vector<vector<int>>{{5,17,4,1,52,7},{11,11,25,45,8,69},{14,23,25,44,58,15},{22,27,31,36,50,66},{84,28,75,33,55,68}}; }
    mt19937 rng(23);
    for (int it = 0; it < 300 && ok; it++) {
        int m = 1 + rng() % 6, n = 1 + rng() % 6; vector<vector<int>> g(m, vector<int>(n));
        for (auto& r : g) for (auto& x : r) x = 1 + rng() % 9;
        auto c = g;
        if (Solution().diagonalSort(c) != brute(g)) ok = false;
    }
    cout << (ok ? "OK 1329" : "FAIL 1329") << "\n";
}
