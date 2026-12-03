// LC 1074 Number of Submatrices That Sum to Target
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int numSubmatrixSumTarget(vector<vector<int>>& matrix, int target) {
        int m = matrix.size(), n = matrix[0].size();
        int ans = 0;
        for (int top = 0; top < m; top++) {
            vector<int> col(n, 0);                       // col[j] = sum of matrix[top..bottom][j]
            for (int bottom = top; bottom < m; bottom++) {
                for (int j = 0; j < n; j++) col[j] += matrix[bottom][j];
                // now a 1D problem: count subarrays of col with sum == target (prefix sums + hash map)
                unordered_map<int, int> seen;
                seen[0] = 1;
                int pre = 0;
                for (int j = 0; j < n; j++) {
                    pre += col[j];
                    auto it = seen.find(pre - target);   // earlier prefix p with pre - p == target
                    if (it != seen.end()) ans += it->second;
                    seen[pre]++;
                }
            }
        }
        return ans;
    }
};
// ---- tests ----
int brute(vector<vector<int>> a, int t) {
    int m = a.size(), n = a[0].size(), c = 0;
    for (int r1 = 0; r1 < m; r1++) for (int r2 = r1; r2 < m; r2++) for (int c1 = 0; c1 < n; c1++) for (int c2 = c1; c2 < n; c2++) {
        int s = 0; for (int i = r1; i <= r2; i++) for (int j = c1; j <= c2; j++) s += a[i][j]; if (s == t) c++;
    }
    return c;
}
int main() {
    bool ok = true;
    { vector<vector<int>> a{{0,1,0},{1,1,1},{0,1,0}}; ok &= Solution().numSubmatrixSumTarget(a, 0) == 4; }
    { vector<vector<int>> a{{1,-1},{-1,1}}; ok &= Solution().numSubmatrixSumTarget(a, 0) == 5; }
    { vector<vector<int>> a{{904}}; ok &= Solution().numSubmatrixSumTarget(a, 0) == 0; }
    mt19937 rng(27);
    for (int it = 0; it < 400 && ok; it++) {
        int m = 1 + rng() % 5, n = 1 + rng() % 5; vector<vector<int>> a(m, vector<int>(n)); for (auto& r : a) for (auto& x : r) x = (int)(rng() % 7) - 3;
        int t = (int)(rng() % 9) - 4;
        if (Solution().numSubmatrixSumTarget(a, t) != brute(a, t)) ok = false;
    }
    cout << (ok ? "OK 1074" : "FAIL 1074") << "\n";
}
