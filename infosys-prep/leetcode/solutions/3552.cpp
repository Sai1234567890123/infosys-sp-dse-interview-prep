// LC 3552 Grid Teleportation Traversal
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minMoves(vector<string>& matrix) {
        int m = matrix.size(), n = matrix[0].size();
        if (matrix[m - 1][n - 1] == '#') return -1;
        vector<vector<int>> portals(26);               // cells of each portal letter
        for (int r = 0; r < m; r++)
            for (int c = 0; c < n; c++)
                if (isupper(matrix[r][c])) portals[matrix[r][c] - 'A'].push_back(r * n + c);
        // 0-1 BFS: a step costs 1 (push back), a teleport costs 0 (push front).
        // The first time a letter's cell is popped is at the smallest distance any of its cells can have,
        // so teleporting from there is the only use of that letter we ever need -> mark it used globally.
        vector<int> dist(m * n, INT_MAX);
        vector<bool> used(26, false);
        deque<int> dq;
        dist[0] = 0; dq.push_back(0);
        int dr[4] = {1, -1, 0, 0}, dc[4] = {0, 0, 1, -1};
        while (!dq.empty()) {
            int id = dq.front(); dq.pop_front();
            int r = id / n, c = id % n, d = dist[id];
            if (id == m * n - 1) return d;
            char ch = matrix[r][c];
            if (isupper(ch) && !used[ch - 'A']) {
                used[ch - 'A'] = true;
                for (int t : portals[ch - 'A'])
                    if (dist[t] > d) { dist[t] = d; dq.push_front(t); }
            }
            for (int k = 0; k < 4; k++) {
                int nr = r + dr[k], nc = c + dc[k];
                if (nr < 0 || nr >= m || nc < 0 || nc >= n || matrix[nr][nc] == '#') continue;
                int nid = nr * n + nc;
                if (dist[nid] > d + 1) { dist[nid] = d + 1; dq.push_back(nid); }
            }
        }
        return -1;
    }
};
// ---- tests ----
int brute(vector<string>& g) { // Dijkstra over (cell, set of used letters); teleport is optional
    int m = g.size(), n = g[0].size();
    map<pair<int, int>, int> dist; priority_queue<tuple<int, int, int>, vector<tuple<int, int, int>>, greater<>> pq;
    dist[{0, 0}] = 0; pq.push({0, 0, 0});
    int dr[4] = {1, -1, 0, 0}, dc[4] = {0, 0, 1, -1};
    while (!pq.empty()) {
        auto [d, id, mask] = pq.top(); pq.pop();
        if (dist[{id, mask}] < d) continue;
        if (id == m * n - 1) return d;
        int r = id / n, c = id % n;
        auto relax = [&](int nid, int nm, int nd) { auto key = make_pair(nid, nm); if (!dist.count(key) || dist[key] > nd) { dist[key] = nd; pq.push({nd, nid, nm}); } };
        for (int k = 0; k < 4; k++) { int a = r + dr[k], b = c + dc[k]; if (a >= 0 && a < m && b >= 0 && b < n && g[a][b] != '#') relax(a * n + b, mask, d + 1); }
        char ch = g[r][c];
        if (isupper(ch) && !(mask >> (ch - 'A') & 1))
            for (int a = 0; a < m; a++) for (int b = 0; b < n; b++) if (g[a][b] == ch && a * n + b != id) relax(a * n + b, mask | 1 << (ch - 'A'), d);
    }
    return -1;
}
int main() {
    bool ok = true;
    {
        vector<string> g = {"A..",".A.","..."}; if (Solution().minMoves(g) != 2) { ok = false; cout << "FAIL 3552 ex1\n"; }
    }
    {
        vector<string> g = {".#...",".#.#.",".#.#.","...#."}; if (Solution().minMoves(g) != 13) { ok = false; cout << "FAIL 3552 ex2\n"; }
    }
    mt19937 rng(39);
    const char* pool = "....##ABC";
    for (int t = 0; t < 500 && ok; t++) {
        int m = rng() % 5 + 1, n = rng() % 5 + 1; vector<string> g(m, string(n, '.'));
        for (auto& row : g) for (auto& c : row) c = pool[rng() % 9];
        if (g[0][0] == '#') g[0][0] = '.';
        if (Solution().minMoves(g) != brute(g)) { ok = false; cout << "FAIL 3552 brute\n"; for (auto& r : g) cout << r << "\n"; }
    }
    if (ok) cout << "OK 3552\n";
}
