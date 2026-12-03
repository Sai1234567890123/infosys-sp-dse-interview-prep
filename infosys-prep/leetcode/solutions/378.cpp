// LC 378 Kth Smallest Element in a Sorted Matrix
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int kthSmallest(vector<vector<int>>& matrix, int k) {
        int n = matrix.size();
        // count of cells <= x, walking a staircase from the bottom-left corner: O(n)
        auto countLE = [&](long long x) {
            long long cnt = 0; int r = n - 1, c = 0;
            while (r >= 0 && c < n) {
                if (matrix[r][c] <= x) { cnt += r + 1; c++; }   // whole column c down to row r is <= x
                else r--;
            }
            return cnt;
        };
        long long lo = matrix[0][0], hi = matrix[n - 1][n - 1];
        while (lo < hi) {                       // smallest x with countLE(x) >= k
            long long mid = lo + (hi - lo) / 2; // floor even for negatives, since hi - lo >= 0
            if (countLE(mid) >= k) hi = mid; else lo = mid + 1;
        }
        return (int)lo;                         // that x is always a value in the matrix
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<vector<int>> m{{1,5,9},{10,11,13},{12,13,15}}; ok &= Solution().kthSmallest(m, 8) == 13; }
    { vector<vector<int>> m{{-5}}; ok &= Solution().kthSmallest(m, 1) == -5; }
    mt19937 rng(26);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 6; vector<vector<int>> m(n, vector<int>(n));
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) {   // build sorted rows/cols with random steps
            int base = (int)(rng() % 7) - 3 - 1000000000 + (int)(rng() % 2) * 1000000000;
            if (i == 0 && j == 0) m[i][j] = base;
            else m[i][j] = max(i ? m[i-1][j] : INT_MIN, j ? m[i][j-1] : INT_MIN) + (int)(rng() % 3);
        }
        vector<int> all; for (auto& r : m) for (int x : r) all.push_back(x); sort(all.begin(), all.end());
        int k = 1 + rng() % (n * n);
        if (Solution().kthSmallest(m, k) != all[k - 1]) ok = false;
    }
    cout << (ok ? "OK 378" : "FAIL 378") << "\n";
}
