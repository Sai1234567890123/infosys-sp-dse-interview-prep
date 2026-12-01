// LC 1547 Minimum Cost to Cut a Stick
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minCost(int n, vector<int>& cuts) {
        vector<int> c = cuts;
        c.push_back(0); c.push_back(n);          // stick ends as sentinel cut points
        sort(c.begin(), c.end());
        int m = c.size();
        // dp[i][j] = min cost to make every cut strictly between c[i] and c[j]
        vector<vector<int>> dp(m, vector<int>(m, 0));
        for (int len = 2; len < m; len++)
            for (int i = 0; i + len < m; i++) {
                int j = i + len;
                dp[i][j] = INT_MAX;
                for (int k = i + 1; k < j; k++)          // c[k] is the FIRST cut on piece (i, j)
                    dp[i][j] = min(dp[i][j], dp[i][k] + dp[k][j]);
                dp[i][j] += c[j] - c[i];                 // that first cut costs the piece length
            }
        return dp[0][m - 1];
    }
};
// ---- tests ----
int brute(int n, vector<int> cuts) {
    sort(cuts.begin(), cuts.end()); int best = INT_MAX;
    do {
        set<int> pts = {0, n}; int cost = 0;
        for (int x : cuts) { auto it = pts.upper_bound(x); cost += *it - *prev(it); pts.insert(x); }
        best = min(best, cost);
    } while (next_permutation(cuts.begin(), cuts.end()));
    return best;
}
int main() {
    bool ok = true;
    vector<int> c1 = {1,3,4,5}, c2 = {5,6,1,4,2};
    if (Solution().minCost(7, c1) != 16) { ok = false; printf("FAIL 1547 ex1\n"); }
    if (Solution().minCost(9, c2) != 22) { ok = false; printf("FAIL 1547 ex2\n"); }
    mt19937 rng(22);
    for (int it = 0; it < 300; it++) {
        int n = rng()%15+2; vector<int> all; for (int i = 1; i < n; i++) all.push_back(i); shuffle(all.begin(), all.end(), rng);
        int m = rng()%min(n-1, 6)+1; vector<int> cuts(all.begin(), all.begin()+m);
        if (Solution().minCost(n, cuts) != brute(n, cuts)) { ok = false; printf("FAIL 1547 brute\n"); break; }
    }
    if (ok) printf("OK 1547\n");
}
