// LC 1765 Map of Highest Peak
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<vector<int>> highestPeak(vector<vector<int>>& isWater) {
        int m = isWater.size(), n = isWater[0].size();
        vector<vector<int>> h(m, vector<int>(n, -1));   // -1 = not assigned yet
        queue<pair<int,int>> q;
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++)
                if (isWater[i][j]) { h[i][j] = 0; q.push({i, j}); }   // all water cells are sources
        int dr[4] = {1, -1, 0, 0}, dc[4] = {0, 0, 1, -1};
        while (!q.empty()) {
            auto [r, c] = q.front(); q.pop();
            for (int d = 0; d < 4; d++) {
                int nr = r + dr[d], nc = c + dc[d];
                if (nr < 0 || nc < 0 || nr >= m || nc >= n || h[nr][nc] != -1) continue;
                h[nr][nc] = h[r][c] + 1;   // first time reached = distance to nearest water
                q.push({nr, nc});
            }
        }
        return h;
    }
};
// ---- tests ----
// valid: water = 0, neighbours differ by <= 1, heights >= 0, and max height equals the best possible
bool valid(const vector<vector<int>>& w, const vector<vector<int>>& h, int bestMax) {
    int m = w.size(), n = w[0].size(), mx = 0;
    for (int i = 0; i < m; i++) for (int j = 0; j < n; j++) {
        if (h[i][j] < 0) return false;
        if (w[i][j] && h[i][j] != 0) return false;
        if (i + 1 < m && abs(h[i][j] - h[i+1][j]) > 1) return false;
        if (j + 1 < n && abs(h[i][j] - h[i][j+1]) > 1) return false;
        mx = max(mx, h[i][j]);
    }
    return mx == bestMax;
}
int bruteMax(const vector<vector<int>>& w) {   // nearest water by Manhattan distance (no obstacles)
    int m = w.size(), n = w[0].size(), mx = 0;
    for (int i = 0; i < m; i++) for (int j = 0; j < n; j++) {
        int d = INT_MAX;
        for (int a = 0; a < m; a++) for (int b = 0; b < n; b++) if (w[a][b]) d = min(d, abs(i-a) + abs(j-b));
        mx = max(mx, d);
    }
    return mx;
}
int main() {
    bool ok = true;
    { vector<vector<int>> w{{0,1},{0,0}}; auto h = Solution().highestPeak(w); ok &= valid(w, h, 2); }
    { vector<vector<int>> w{{0,0,1},{1,0,0},{0,0,0}}; auto h = Solution().highestPeak(w); ok &= valid(w, h, 2); }
    mt19937 rng(3);
    for (int it = 0; it < 400 && ok; it++) {
        int m = 1 + rng() % 6, n = 1 + rng() % 6;
        vector<vector<int>> w(m, vector<int>(n));
        for (auto &r : w) for (auto &x : r) x = rng() % 5 == 0;
        w[rng() % m][rng() % n] = 1;
        auto h = Solution().highestPeak(w);
        if (!valid(w, h, bruteMax(w))) ok = false;
    }
    cout << (ok ? "OK 1765" : "FAIL 1765") << "\n";
}
