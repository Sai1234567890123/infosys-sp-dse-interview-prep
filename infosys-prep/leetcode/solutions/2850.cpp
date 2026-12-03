// LC 2850 Minimum Moves to Spread Stones Over Grid
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumMoves(vector<vector<int>>& grid) {
        vector<pair<int,int>> extra, empty;          // one entry per surplus stone / per empty cell
        for (int i = 0; i < 3; i++)
            for (int j = 0; j < 3; j++) {
                for (int t = 1; t < grid[i][j]; t++) extra.push_back({i, j});
                if (grid[i][j] == 0) empty.push_back({i, j});
            }
        // a stone needs |dr|+|dc| moves to reach a cell; try every matching of surplus stones to empty cells
        int best = INT_MAX;
        sort(empty.begin(), empty.end());
        do {
            int cost = 0;
            for (size_t k = 0; k < extra.size(); k++)
                cost += abs(extra[k].first - empty[k].first) + abs(extra[k].second - empty[k].second);
            best = min(best, cost);
        } while (next_permutation(empty.begin(), empty.end()));
        return best;
    }
};
// ---- tests ----
int bfs(vector<vector<int>> g) {   // BFS over whole grid states (states are small)
    auto enc = [](const vector<vector<int>> &g) { long long c = 0; for (auto &r : g) for (int x : r) c = c * 10 + x; return c; };
    map<long long,int> dist; queue<vector<vector<int>>> q; q.push(g); dist[enc(g)] = 0;
    int dr[] = {0,0,1,-1}, dc[] = {1,-1,0,0};
    while (!q.empty()) {
        auto u = q.front(); q.pop(); int d = dist[enc(u)];
        bool done = true; for (auto &r : u) for (int x : r) if (x != 1) done = false;
        if (done) return d;
        for (int i = 0; i < 3; i++) for (int j = 0; j < 3; j++) if (u[i][j] > 1)
            for (int k = 0; k < 4; k++) {
                int a = i + dr[k], b = j + dc[k]; if (a < 0 || b < 0 || a > 2 || b > 2) continue;
                auto v = u; v[i][j]--; v[a][b]++;
                if (!dist.count(enc(v))) { dist[enc(v)] = d + 1; q.push(v); }
            }
    }
    return -1;
}
int main() {
    bool ok = true;
    { vector<vector<int>> g{{1,1,0},{1,1,1},{1,2,1}}; ok &= Solution().minimumMoves(g) == 3; }
    { vector<vector<int>> g{{1,3,0},{1,0,0},{1,0,3}}; ok &= Solution().minimumMoves(g) == 4; }
    mt19937 rng(2850);
    for (int it = 0; it < 200 && ok; it++) {
        vector<vector<int>> g(3, vector<int>(3, 0));
        for (int s = 0; s < 9; s++) g[rng() % 3][rng() % 3]++;
        if (Solution().minimumMoves(g) != bfs(g)) { ok = false; cout << "FAIL 2850 brute\n"; }
    }
    cout << (ok ? "OK 2850" : "FAIL 2850") << "\n";
}
