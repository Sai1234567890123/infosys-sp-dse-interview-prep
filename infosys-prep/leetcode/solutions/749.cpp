// LC 749 Contain Virus
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int containVirus(vector<vector<int>>& g) {
        int m = g.size(), n = g[0].size(), total = 0;
        int dr[4] = {1, -1, 0, 0}, dc[4] = {0, 0, 1, -1};
        while (true) {
            // 1 = active virus, -1 = walled off (inactive), 0 = clean
            vector<vector<int>> seen(m, vector<int>(n, 0));
            vector<vector<pair<int,int>>> regions;
            vector<set<pair<int,int>>> threat;      // clean cells each region would infect
            vector<int> walls;
            for (int i = 0; i < m; i++) for (int j = 0; j < n; j++) {
                if (g[i][j] != 1 || seen[i][j]) continue;
                regions.push_back({}); threat.push_back({}); walls.push_back(0);
                vector<pair<int,int>> st{{i, j}}; seen[i][j] = 1;
                while (!st.empty()) {                   // DFS one region
                    auto [r, c] = st.back(); st.pop_back();
                    regions.back().push_back({r, c});
                    for (int d = 0; d < 4; d++) {
                        int nr = r + dr[d], nc = c + dc[d];
                        if (nr < 0 || nc < 0 || nr >= m || nc >= n) continue;
                        if (g[nr][nc] == 0) { threat.back().insert({nr, nc}); walls.back()++; }  // one wall per shared edge
                        else if (g[nr][nc] == 1 && !seen[nr][nc]) { seen[nr][nc] = 1; st.push_back({nr, nc}); }
                    }
                }
            }
            if (regions.empty()) break;
            int best = 0;
            for (int k = 1; k < (int)regions.size(); k++) if (threat[k].size() > threat[best].size()) best = k;
            if (threat[best].empty()) break;            // nothing left to spread
            total += walls[best];
            for (auto [r, c] : regions[best]) g[r][c] = -1;   // quarantined forever
            for (int k = 0; k < (int)regions.size(); k++)
                if (k != best) for (auto [r, c] : threat[k]) g[r][c] = 1;   // the others spread
        }
        return total;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<vector<int>> g{{0,1,0,0,0,0,0,1},{0,1,0,0,0,0,0,1},{0,0,0,0,0,0,0,1},{0,0,0,0,0,0,0,0}}; ok &= Solution().containVirus(g) == 10; }
    { vector<vector<int>> g{{1,1,1},{1,0,1},{1,1,1}}; ok &= Solution().containVirus(g) == 4; }
    { vector<vector<int>> g{{1,1,1,0,0,0,0,0,0},{1,0,1,0,1,1,1,1,1},{1,1,1,0,0,0,0,0,0}}; ok &= Solution().containVirus(g) == 13; }
    cout << (ok ? "OK 749" : "FAIL 749") << "\n";
}
