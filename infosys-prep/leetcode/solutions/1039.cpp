// LC 1039 Minimum Score Triangulation of Polygon
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minScoreTriangulation(vector<int>& values) {
        int n = values.size();
        // dp[i][j] = min score to triangulate the sub-polygon with vertices i..j
        vector<vector<int>> dp(n, vector<int>(n, 0));
        for (int len = 2; len < n; len++)
            for (int i = 0; i + len < n; i++) {
                int j = i + len;
                dp[i][j] = INT_MAX;
                // edge (i, j) belongs to exactly one triangle (i, k, j); it splits the rest in two
                for (int k = i + 1; k < j; k++)
                    dp[i][j] = min(dp[i][j], dp[i][k] + dp[k][j] + values[i] * values[k] * values[j]);
            }
        return dp[0][n - 1];
    }
};
// ---- tests ----
int brute(vector<int> v) {   // remove an "ear" vertex in every possible way
    int n = v.size();
    if (n == 3) return v[0] * v[1] * v[2];
    int best = INT_MAX;
    for (int i = 0; i < n; i++) {
        int cost = v[(i+n-1)%n] * v[i] * v[(i+1)%n];
        vector<int> w; for (int j = 0; j < n; j++) if (j != i) w.push_back(v[j]);
        best = min(best, cost + brute(w));
    }
    return best;
}
int main() {
    bool ok = true;
    vector<pair<vector<int>,int>> ex = {{{1,2,3},6},{{3,7,4,5},144},{{1,3,1,4,1,5},13}};
    for (auto& [v, e] : ex) if (Solution().minScoreTriangulation(v) != e) { ok = false; printf("FAIL 1039 example\n"); }
    mt19937 rng(29);
    for (int it = 0; it < 200; it++) {
        vector<int> v(rng()%5+3); for (auto& x : v) x = rng()%9+1;
        if (Solution().minScoreTriangulation(v) != brute(v)) { ok = false; printf("FAIL 1039 brute\n"); break; }
    }
    if (ok) printf("OK 1039\n");
}
