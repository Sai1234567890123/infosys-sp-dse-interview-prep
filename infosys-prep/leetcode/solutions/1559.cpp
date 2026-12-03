// LC 1559 Detect Cycles in 2D Grid
#include <bits/stdc++.h>
using namespace std;
class Solution {
    vector<int> par;
    int find(int x) { while (par[x] != x) x = par[x] = par[par[x]]; return x; }
public:
    bool containsCycle(vector<vector<char>>& grid) {
        int m = grid.size(), n = grid[0].size();
        par.resize(m * n);
        iota(par.begin(), par.end(), 0);
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++) {
                // only look right and down, so each edge is added once
                if (j + 1 < n && grid[i][j] == grid[i][j + 1]) {
                    int a = find(i * n + j), b = find(i * n + j + 1);
                    if (a == b) return true;              // edge inside one component closes a cycle
                    par[a] = b;
                }
                if (i + 1 < m && grid[i][j] == grid[i + 1][j]) {
                    int a = find(i * n + j), b = find((i + 1) * n + j);
                    if (a == b) return true;
                    par[a] = b;
                }
            }
        return false;
    }
};
// ---- tests ----
// brute: a component has a cycle iff (#edges >= #vertices)
bool brute(vector<vector<char>>& g) {
    int m = g.size(), n = g[0].size();
    vector<vector<int>> comp(m, vector<int>(n, -1));
    int id = 0;
    for (int i = 0; i < m; i++) for (int j = 0; j < n; j++) if (comp[i][j] < 0) {
        long long V = 0, E2 = 0; vector<pair<int,int>> st{{i, j}}; comp[i][j] = id;
        while (!st.empty()) { auto [r, c] = st.back(); st.pop_back(); V++;
            int dr[4] = {1,-1,0,0}, dc[4] = {0,0,1,-1};
            for (int k = 0; k < 4; k++) { int a = r + dr[k], b = c + dc[k];
                if (a < 0 || b < 0 || a >= m || b >= n || g[a][b] != g[r][c]) continue;
                E2++; if (comp[a][b] < 0) { comp[a][b] = id; st.push_back({a, b}); } } }
        if (E2 / 2 >= V) return true;
        id++;
    }
    return false;
}
int main() {
    bool ok = true;
    auto mk = [](vector<string> v) { vector<vector<char>> g; for (auto &s : v) g.push_back(vector<char>(s.begin(), s.end())); return g; };
    { auto g = mk({"aaaa","abba","abba","aaaa"}); ok &= Solution().containsCycle(g) == true; }
    { auto g = mk({"ccca","cdcc","ccec","fccc"}); ok &= Solution().containsCycle(g) == true; }
    { auto g = mk({"abb","bzb","bba"}); ok &= Solution().containsCycle(g) == false; }
    if (!ok) { cout << "FAIL 1559 examples\n"; return 0; }
    mt19937 rng(13);
    for (int it = 0; it < 500; it++) {
        int m = 1 + rng() % 5, n = 1 + rng() % 5, c = 1 + rng() % 3;
        vector<vector<char>> g(m, vector<char>(n));
        for (auto &r : g) for (auto &x : r) x = 'a' + rng() % c;
        if (Solution().containsCycle(g) != brute(g)) { cout << "FAIL 1559 brute\n"; return 0; }
    }
    cout << "OK 1559\n";
}
