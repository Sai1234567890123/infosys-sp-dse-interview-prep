// LC 1210 Minimum Moves to Reach Target with Rotations
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumMoves(vector<vector<int>>& grid) {
        int n = grid.size();
        auto free_ = [&](int r, int c) { return r >= 0 && r < n && c >= 0 && c < n && grid[r][c] == 0; };
        // state: tail cell (r, c) and orientation o (0 = horizontal: head at (r, c+1); 1 = vertical: head at (r+1, c))
        vector<vector<array<int, 2>>> dist(n, vector<array<int, 2>>(n, {-1, -1}));
        queue<array<int, 3>> q;
        dist[0][0][0] = 0; q.push({0, 0, 0});
        while (!q.empty()) {
            auto [r, c, o] = q.front(); q.pop();
            int d = dist[r][c][o];
            if (r == n - 1 && c == n - 2 && o == 0) return d;
            auto go = [&](int nr, int nc, int no) {
                if (dist[nr][nc][no] == -1) { dist[nr][nc][no] = d + 1; q.push({nr, nc, no}); }
            };
            if (o == 0) {
                if (free_(r, c + 2)) go(r, c + 1, 0);                        // right
                if (free_(r + 1, c) && free_(r + 1, c + 1)) {
                    go(r + 1, c, 0);                                         // down
                    go(r, c, 1);                                             // rotate clockwise
                }
            } else {
                if (free_(r + 2, c)) go(r + 1, c, 1);                        // down
                if (free_(r, c + 1) && free_(r + 1, c + 1)) {
                    go(r, c + 1, 1);                                         // right
                    go(r, c, 0);                                             // rotate counterclockwise
                }
            }
        }
        return -1;
    }
};
// ---- tests ----
// brute: BFS on explicit cell pairs, moves written from the statement
int brute(const vector<vector<int>>& g) {
    int n = g.size();
    auto ok = [&](int r, int c) { return r >= 0 && r < n && c >= 0 && c < n && g[r][c] == 0; };
    typedef array<int, 4> S;  // r1,c1,r2,c2
    map<S, int> d; deque<S> q; S s = {0, 0, 0, 1}; d[s] = 0; q.push_back(s);
    while (!q.empty()) {
        S u = q.front(); q.pop_front();
        if (u == S{n - 1, n - 2, n - 1, n - 1}) return d[u];
        vector<S> nx;
        for (auto [dr, dc] : vector<pair<int,int>>{{0, 1}, {1, 0}})
            if (ok(u[0] + dr, u[1] + dc) && ok(u[2] + dr, u[3] + dc)) nx.push_back({u[0] + dr, u[1] + dc, u[2] + dr, u[3] + dc});
        if (u[0] == u[2] && ok(u[0] + 1, u[1]) && ok(u[2] + 1, u[3])) nx.push_back({u[0], u[1], u[0] + 1, u[1]});
        if (u[1] == u[3] && ok(u[0], u[1] + 1) && ok(u[2], u[3] + 1)) nx.push_back({u[0], u[1], u[0], u[1] + 1});
        for (auto& v : nx) if (!d.count(v)) { d[v] = d[u] + 1; q.push_back(v); }
    }
    return -1;
}
int main() {
    bool ok = true;
    {
        vector<vector<int>> g = {{0,0,0,0,0,1},{1,1,0,0,1,0},{0,0,0,0,1,1},{0,0,1,0,1,0},{0,1,1,0,0,0},{0,1,1,0,0,0}};
        int got = Solution().minimumMoves(g);
        if (got != 11) { ok = false; cout << "FAIL 1210 ex1 got " << got << "\n"; }
    }
    {
        vector<vector<int>> g = {{0,0,1,1,1,1},{0,0,0,0,1,1},{1,1,0,0,0,1},{1,1,1,0,0,1},{1,1,1,0,0,1},{1,1,1,0,0,0}};
        int got = Solution().minimumMoves(g);
        if (got != 9) { ok = false; cout << "FAIL 1210 ex2 got " << got << "\n"; }
    }
    mt19937 rng(1210);
    for (int t = 0; t < 400 && ok; t++) {
        int n = rng() % 5 + 2; vector<vector<int>> g(n, vector<int>(n));
        for (auto& r : g) for (auto& x : r) x = (rng() % 4 == 0);
        g[0][0] = g[0][1] = 0;
        int a = Solution().minimumMoves(g), b = brute(g);
        if (a != b) { ok = false; cout << "FAIL 1210 random got " << a << " exp " << b << "\n"; }
    }
    if (ok) cout << "OK 1210\n";
}
