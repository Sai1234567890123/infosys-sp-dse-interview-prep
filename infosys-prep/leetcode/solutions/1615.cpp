// LC 1615 Maximal Network Rank
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maximalNetworkRank(int n, vector<vector<int>>& roads) {
        vector<int> deg(n, 0);
        vector<vector<bool>> conn(n, vector<bool>(n, false));
        for (auto& r : roads) {
            deg[r[0]]++; deg[r[1]]++;
            conn[r[0]][r[1]] = conn[r[1]][r[0]] = true;
        }
        int best = 0;
        for (int i = 0; i < n; i++)
            for (int j = i + 1; j < n; j++)               // shared road is counted once
                best = max(best, deg[i] + deg[j] - (conn[i][j] ? 1 : 0));
        return best;
    }
};
// ---- tests ----
int main() {
    Solution sol; bool ok = true;
    vector<vector<int>> a = {{0,1},{0,3},{1,2},{1,3}}, b = {{0,1},{0,3},{1,2},{1,3},{2,3},{2,4}}, c = {{0,1},{1,2},{2,3},{2,4},{5,6},{5,7}};
    ok &= sol.maximalNetworkRank(4, a) == 4;
    ok &= sol.maximalNetworkRank(5, b) == 5;
    ok &= sol.maximalNetworkRank(8, c) == 5;
    mt19937 rng(131);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 7 + 2; vector<vector<int>> r;
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) if (rng() % 2) r.push_back({i, j});
        int br = 0;
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) { int c2 = 0; for (auto& e : r) c2 += (e[0] == i || e[1] == i || e[0] == j || e[1] == j); br = max(br, c2); }
        if (sol.maximalNetworkRank(n, r) != br) ok = false;
    }
    puts(ok ? "OK 1615" : "FAIL 1615");
}
