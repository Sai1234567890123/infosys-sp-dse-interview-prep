// LC 74 Search a 2D Matrix
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool searchMatrix(vector<vector<int>>& matrix, int target) {
        int m = matrix.size(), n = matrix[0].size();
        // Rows are sorted and each row starts after the previous one ends,
        // so the matrix read row by row is one sorted array of length m*n.
        int lo = 0, hi = m * n - 1;
        while (lo <= hi) {
            int mid = lo + (hi - lo) / 2;
            int v = matrix[mid / n][mid % n];      // index -> (row, col)
            if (v == target) return true;
            if (v < target) lo = mid + 1; else hi = mid - 1;
        }
        return false;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    vector<vector<int>> a{{1,3,5,7},{10,11,16,20},{23,30,34,60}};
    ok &= Solution().searchMatrix(a, 3) == true;
    ok &= Solution().searchMatrix(a, 13) == false;
    mt19937 rng(20);
    for (int it = 0; it < 300 && ok; it++) {
        int m = 1 + rng() % 5, n = 1 + rng() % 5; vector<int> v(m * n); int cur = -20;
        for (auto &x : v) { cur += 1 + rng() % 3; x = cur; }
        vector<vector<int>> g(m, vector<int>(n)); for (int i = 0; i < m * n; i++) g[i / n][i % n] = v[i];
        int t = (int)(rng() % 60) - 25;
        if (Solution().searchMatrix(g, t) != (find(v.begin(), v.end(), t) != v.end())) ok = false;
    }
    cout << (ok ? "OK 74" : "FAIL 74") << "\n";
}
