// LC 1901 Find a Peak Element II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> findPeakGrid(vector<vector<int>>& mat) {
        int m = mat.size();
        int lo = 0, hi = m - 1;                                    // binary search over rows
        while (lo <= hi) {
            int mid = (lo + hi) / 2;
            int j = max_element(mat[mid].begin(), mat[mid].end()) - mat[mid].begin();   // row maximum
            int up = mid > 0 ? mat[mid-1][j] : -1, down = mid + 1 < m ? mat[mid+1][j] : -1;
            // the row max already beats its left/right neighbours; only up/down can be bigger
            if (mat[mid][j] > up && mat[mid][j] > down) return {mid, j};
            if (up > mat[mid][j]) hi = mid - 1;                    // climbing up must end in a peak above
            else lo = mid + 1;                                     // otherwise climb down
        }
        return {-1, -1};                                           // never reached
    }
};
// ---- tests ----
bool isPeak(vector<vector<int>>& g, vector<int> p) {
    int m = g.size(), n = g[0].size(), i = p[0], j = p[1];
    if (i < 0 || i >= m || j < 0 || j >= n) return false;
    int di[4] = {-1,1,0,0}, dj[4] = {0,0,-1,1};
    for (int d = 0; d < 4; d++) { int a = i + di[d], b = j + dj[d]; if (a >= 0 && a < m && b >= 0 && b < n && g[a][b] >= g[i][j]) return false; }
    return true;
}
int main() {
    bool ok = true;
    vector<vector<int>> a{{1,4},{3,2}}, b{{10,20,15},{21,30,14},{7,16,32}};
    ok &= isPeak(a, Solution().findPeakGrid(a));
    ok &= isPeak(b, Solution().findPeakGrid(b));
    mt19937 rng(22);
    for (int it = 0; it < 500 && ok; it++) {
        int m = 1 + rng() % 6, n = 1 + rng() % 6; vector<int> v(m * n); iota(v.begin(), v.end(), 1); shuffle(v.begin(), v.end(), rng);
        vector<vector<int>> g(m, vector<int>(n)); for (int i = 0; i < m * n; i++) g[i / n][i % n] = v[i];
        if (!isPeak(g, Solution().findPeakGrid(g))) ok = false;
    }
    cout << (ok ? "OK 1901" : "FAIL 1901") << "\n";
}
