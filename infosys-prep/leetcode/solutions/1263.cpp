// LC 1263 Minimum Moves to Move a Box to Their Target Location
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minPushBox(vector<vector<char>>& grid) {
        int m = grid.size(), n = grid[0].size(), N = m * n;
        int box = 0, player = 0, target = 0;
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 'B') box = i * n + j;
                if (grid[i][j] == 'S') player = i * n + j;
                if (grid[i][j] == 'T') target = i * n + j;
            }
        auto open = [&](int r, int c) { return r >= 0 && r < m && c >= 0 && c < n && grid[r][c] != '#'; };
        int dr[4] = {1, -1, 0, 0}, dc[4] = {0, 0, 1, -1};
        // state = (box, player). Walking costs 0 pushes, pushing costs 1 -> 0-1 BFS with a deque
        vector<int> dist(N * N, INT_MAX);
        deque<array<int, 3>> dq;                         // {pushes, box, player}
        dist[box * N + player] = 0;
        dq.push_back({0, box, player});
        while (!dq.empty()) {
            auto [d, b, p] = dq.front(); dq.pop_front();
            if (d > dist[b * N + p]) continue;           // stale entry
            if (b == target) return d;                   // first pop of the target has the fewest pushes
            int pr = p / n, pc = p % n;
            for (int k = 0; k < 4; k++) {
                int nr = pr + dr[k], nc = pc + dc[k];
                if (!open(nr, nc)) continue;
                int np = nr * n + nc;
                if (np == b) {                           // walking into the box pushes it one step
                    int br = nr + dr[k], bc = nc + dc[k];
                    if (!open(br, bc)) continue;
                    int nb = br * n + bc;
                    if (d + 1 < dist[nb * N + np]) { dist[nb * N + np] = d + 1; dq.push_back({d + 1, nb, np}); }
                } else if (d < dist[b * N + np]) {       // plain walk, free
                    dist[b * N + np] = d;
                    dq.push_front({d, b, np});
                }
            }
        }
        return -1;
    }
};
// ---- tests ----
vector<vector<char>> G(vector<string> rows) { vector<vector<char>> g; for (auto& r : rows) g.push_back(vector<char>(r.begin(), r.end())); return g; }
int brute(vector<vector<char>> grid) {   // BFS on pushes; between pushes check player reachability with a fresh BFS
    int m = grid.size(), n = grid[0].size();
    int bx=0,by=0,sx=0,sy=0,tx=0,ty=0;
    for (int i = 0; i < m; i++) for (int j = 0; j < n; j++) { if (grid[i][j]=='B'){bx=i;by=j;} if(grid[i][j]=='S'){sx=i;sy=j;} if(grid[i][j]=='T'){tx=i;ty=j;} }
    auto open = [&](int r, int c) { return r >= 0 && r < m && c >= 0 && c < n && grid[r][c] != '#'; };
    int dr[4] = {1,-1,0,0}, dc[4] = {0,0,1,-1};
    auto reach = [&](int fr, int fc, int tr, int tc, int br, int bc) {
        vector<vector<int>> vis(m, vector<int>(n, 0)); queue<pair<int,int>> q; q.push({fr,fc}); vis[fr][fc]=1;
        while(!q.empty()){ auto [r,c]=q.front(); q.pop(); if(r==tr&&c==tc) return true;
            for(int k=0;k<4;k++){int nr=r+dr[k],nc=c+dc[k]; if(open(nr,nc)&&!vis[nr][nc]&&!(nr==br&&nc==bc)){vis[nr][nc]=1;q.push({nr,nc});}}}
        return false; };
    set<array<int,4>> seen; queue<pair<array<int,4>,int>> q; q.push({{bx,by,sx,sy},0}); seen.insert({bx,by,sx,sy});
    while(!q.empty()){ auto [st,d]=q.front(); q.pop(); if(st[0]==tx&&st[1]==ty) return d;
        for(int k=0;k<4;k++){ int pr=st[0]-dr[k], pc=st[1]-dc[k], nbr=st[0]+dr[k], nbc=st[1]+dc[k];
            if(!open(pr,pc)||!open(nbr,nbc)) continue;
            if(!reach(st[2],st[3],pr,pc,st[0],st[1])) continue;
            array<int,4> ns{nbr,nbc,st[0],st[1]}; if(seen.insert(ns).second) q.push({ns,d+1}); } }
    return -1;
}
int main() {
    bool ok = true;
    { auto g = G({"######","#T####","#..B.#","#.##.#","#...S#","######"}); ok &= Solution().minPushBox(g) == 3; }
    { auto g = G({"######","#T####","#..B.#","####.#","#...S#","######"}); ok &= Solution().minPushBox(g) == -1; }
    { auto g = G({"######","#T..##","#.#B.#","#....#","#...S#","######"}); ok &= Solution().minPushBox(g) == 5; }
    mt19937 rng(8);
    for (int it = 0; it < 400 && ok; it++) {
        int m = 1 + rng() % 6, n = 1 + rng() % 6; if (m * n < 3) continue;
        vector<string> rows(m, string(n, '.'));
        for (auto& r : rows) for (auto& c : r) if (rng() % 4 == 0) c = '#';
        vector<int> cells(m * n); iota(cells.begin(), cells.end(), 0); shuffle(cells.begin(), cells.end(), rng);
        rows[cells[0] / n][cells[0] % n] = 'B'; rows[cells[1] / n][cells[1] % n] = 'S'; rows[cells[2] / n][cells[2] % n] = 'T';
        auto g = G(rows);
        if (Solution().minPushBox(g) != brute(g)) { ok = false; for (auto& r : rows) cout << r << "\n"; }
    }
    cout << (ok ? "OK 1263" : "FAIL 1263") << "\n";
}
