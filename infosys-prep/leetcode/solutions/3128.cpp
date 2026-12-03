// LC 3128 Right Triangles
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long numberOfRightTriangles(vector<vector<int>>& grid) {
        int n = grid.size(), m = grid[0].size();
        vector<long long> row(n, 0), col(m, 0);         // count of 1s per row / column
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++)
                if (grid[i][j]) row[i]++, col[j]++;
        long long ans = 0;
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++)
                if (grid[i][j]) ans += (row[i] - 1) * (col[j] - 1); // (i,j) is the right-angle corner
        return ans;
    }
};
// ---- tests ----
long long brute(vector<vector<int>>& g) {
    vector<pair<int,int>> p; for (int i = 0; i < (int)g.size(); i++) for (int j = 0; j < (int)g[0].size(); j++) if (g[i][j]) p.push_back({i,j});
    long long c = 0; int k = p.size();
    for (int a = 0; a < k; a++) for (int b = a+1; b < k; b++) for (int d = b+1; d < k; d++) {
        pair<int,int> t[3] = {p[a], p[b], p[d]}; bool ok = false;
        for (int x = 0; x < 3; x++) for (int y = 0; y < 3; y++) for (int z = 0; z < 3; z++)
            if (x!=y && y!=z && x!=z && t[x].first == t[y].first && t[x].second == t[z].second) ok = true;
        c += ok;
    }
    return c;
}
int main() {
    bool ok = true;
    auto chk = [&](vector<vector<int>> g, long long e) { if (Solution().numberOfRightTriangles(g) != e) ok = false, cout << "FAIL 3128 ex\n"; };
    chk({{0,1,0},{0,1,1},{0,1,0}}, 2); chk({{1,0,0,0},{0,1,0,1},{1,0,0,0}}, 0); chk({{1,0,1},{1,0,0},{1,0,0}}, 2);
    mt19937 rng(7);
    for (int t = 0; t < 300; t++) {
        int n = rng()%4+1, m = rng()%4+1; vector<vector<int>> g(n, vector<int>(m)); for (auto& r : g) for (auto& x : r) x = rng()%2;
        if (Solution().numberOfRightTriangles(g) != brute(g)) { ok = false; cout << "FAIL 3128 brute\n"; break; }
    }
    if (ok) cout << "OK 3128\n";
}
