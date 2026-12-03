// LC 1970 Last Day Where You Can Still Cross
#include <bits/stdc++.h>
using namespace std;
class Solution {
    vector<int> p;
    int find(int x) { while (p[x] != x) x = p[x] = p[p[x]]; return x; }
    void unite(int a, int b) { p[find(a)] = find(b); }
public:
    int latestDayToCross(int row, int col, vector<vector<int>>& cells) {
        int N = row * col, TOP = N, BOTTOM = N + 1;   // two virtual nodes
        p.resize(N + 2);
        iota(p.begin(), p.end(), 0);
        vector<char> land(N, 0);
        int dr[] = {1, -1, 0, 0}, dc[] = {0, 0, 1, -1};
        // Go backwards in time: start fully flooded and turn cells back into land.
        // After restoring cells[d], the land is exactly the land of day d.
        for (int d = N - 1; d >= 0; d--) {
            int r = cells[d][0] - 1, c = cells[d][1] - 1, id = r * col + c;
            land[id] = 1;
            if (r == 0) unite(id, TOP);
            if (r == row - 1) unite(id, BOTTOM);
            for (int k = 0; k < 4; k++) {
                int nr = r + dr[k], nc = c + dc[k];
                if (nr >= 0 && nr < row && nc >= 0 && nc < col && land[nr * col + nc]) unite(id, nr * col + nc);
            }
            if (find(TOP) == find(BOTTOM)) return d;  // first time connected going back = last good day
        }
        return 0;
    }
};
// ---- tests ----
int brute(int row, int col, vector<vector<int>>& cells) {
    int last = 0;
    for (int d = 0; d <= row * col; d++) {
        vector<vector<int>> w(row, vector<int>(col, 0));
        for (int i = 0; i < d; i++) w[cells[i][0] - 1][cells[i][1] - 1] = 1;
        vector<vector<int>> seen(row, vector<int>(col, 0)); queue<pair<int,int>> q;
        for (int c = 0; c < col; c++) if (!w[0][c]) { seen[0][c] = 1; q.push({0, c}); }
        bool ok = false;
        while (!q.empty()) { auto [r, c] = q.front(); q.pop(); if (r == row - 1) ok = true;
            int dr[] = {1, -1, 0, 0}, dc[] = {0, 0, 1, -1};
            for (int k = 0; k < 4; k++) { int a = r + dr[k], b = c + dc[k]; if (a >= 0 && a < row && b >= 0 && b < col && !w[a][b] && !seen[a][b]) { seen[a][b] = 1; q.push({a, b}); } } }
        if (ok) last = d;
    }
    return last;
}
int main() {
    bool good = true;
    auto check = [&](int r, int c, vector<vector<int>> cells, int exp) {
        int got = Solution().latestDayToCross(r, c, cells);
        if (got != exp) { good = false; printf("FAIL 1970 got %d exp %d\n", got, exp); }
    };
    check(2, 2, {{1,1},{2,1},{1,2},{2,2}}, 2);
    check(2, 2, {{1,1},{1,2},{2,1},{2,2}}, 1);
    check(3, 3, {{1,2},{2,1},{3,3},{2,2},{1,1},{1,3},{2,3},{3,2},{3,1}}, 3);
    mt19937 rng(48);
    for (int t = 0; t < 300 && good; t++) {
        int r = 2 + rng() % 4, c = 2 + rng() % 4;
        vector<vector<int>> cells;
        for (int i = 1; i <= r; i++) for (int j = 1; j <= c; j++) cells.push_back({i, j});
        shuffle(cells.begin(), cells.end(), rng);
        check(r, c, cells, brute(r, c, cells));
    }
    if (good) puts("OK 1970");
}
