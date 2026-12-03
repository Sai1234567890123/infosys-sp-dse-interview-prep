// LC 2397 Maximum Rows Covered by Columns
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maximumRows(vector<vector<int>>& matrix, int numSelect) {
        int m = matrix.size(), n = matrix[0].size();
        vector<int> rowMask(m, 0);                       // bit j set = row has a 1 in column j
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++) if (matrix[i][j]) rowMask[i] |= 1 << j;
        int best = 0;
        for (int sel = 0; sel < (1 << n); sel++) {       // every set of columns (at most 4096)
            if (__builtin_popcount(sel) != numSelect) continue;
            int covered = 0;
            for (int r : rowMask)
                if ((r & ~sel) == 0) covered++;          // all of the row's 1s are in chosen columns
            best = max(best, covered);
        }
        return best;
    }
};
// ---- tests ----
// brute: choose columns with next_permutation on a 0/1 vector and check cells directly
int brute(vector<vector<int>>& a, int k) {
    int m = a.size(), n = a[0].size(), best = 0;
    vector<int> pick(n, 0); fill(pick.end() - k, pick.end(), 1);
    do {
        int c = 0;
        for (int i = 0; i < m; i++) { bool ok = true; for (int j = 0; j < n; j++) if (a[i][j] && !pick[j]) ok = false; c += ok; }
        best = max(best, c);
    } while (next_permutation(pick.begin(), pick.end()));
    return best;
}
int main() {
    bool ok = true;
    auto check = [&](vector<vector<int>> a, int k, int exp, const char* name) {
        int r = Solution().maximumRows(a, k); if (r != exp) { ok = false; cout << name << " got " << r << " exp " << exp << "\n"; }
    };
    check({{0,0,0},{1,0,1},{0,1,1},{0,0,1}}, 2, 3, "ex1");
    check({{1},{0}}, 1, 2, "ex2");
    mt19937 rng(2397);
    for (int it = 0; it < 400 && ok; it++) {
        int m = 1 + rng() % 6, n = 1 + rng() % 6, k = 1 + rng() % n;
        vector<vector<int>> a(m, vector<int>(n)); for (auto& r : a) for (auto& x : r) x = rng() % 3 == 0;
        check(a, k, brute(a, k), "brute");
    }
    cout << (ok ? "OK 2397" : "FAIL 2397") << "\n";
}
