// LC 1591 Strange Printer II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool isPrintable(vector<vector<int>>& targetGrid) {
        int m = targetGrid.size(), n = targetGrid[0].size();
        const int C = 61;
        vector<int> top(C, INT_MAX), bot(C, -1), lef(C, INT_MAX), rig(C, -1);
        for (int r = 0; r < m; r++)                 // bounding rectangle of every color
            for (int c = 0; c < n; c++) {
                int x = targetGrid[r][c];
                top[x] = min(top[x], r); bot[x] = max(bot[x], r);
                lef[x] = min(lef[x], c); rig[x] = max(rig[x], c);
            }
        // color a must be printed before color b if b shows up inside a's rectangle
        vector<set<int>> after(C);
        vector<int> indeg(C, 0);
        for (int a = 1; a < C; a++) {
            if (bot[a] < 0) continue;
            for (int r = top[a]; r <= bot[a]; r++)
                for (int c = lef[a]; c <= rig[a]; c++) {
                    int b = targetGrid[r][c];
                    if (b != a && after[a].insert(b).second) indeg[b]++;
                }
        }
        // topological sort (Kahn): printable iff there is no cycle
        queue<int> q;
        int present = 0, done = 0;
        for (int a = 1; a < C; a++) if (bot[a] >= 0) { present++; if (indeg[a] == 0) q.push(a); }
        while (!q.empty()) {
            int a = q.front(); q.pop(); done++;
            for (int b : after[a]) if (--indeg[b] == 0) q.push(b);
        }
        return done == present;
    }
};
// ---- tests ----
bool brute(vector<vector<int>>& g) {   // try every printing order of the present colors
    int m = g.size(), n = g[0].size(); set<int> cs; for (auto &r : g) for (int x : r) cs.insert(x);
    vector<int> ord(cs.begin(), cs.end());
    do {
        vector<vector<int>> h(m, vector<int>(n, 0));
        for (int col : ord) {
            int t = m, b = -1, l = n, r = -1;
            for (int i = 0; i < m; i++) for (int j = 0; j < n; j++) if (g[i][j] == col) { t = min(t, i); b = max(b, i); l = min(l, j); r = max(r, j); }
            for (int i = t; i <= b; i++) for (int j = l; j <= r; j++) h[i][j] = col;
        }
        if (h == g) return true;
    } while (next_permutation(ord.begin(), ord.end()));
    return false;
}
int main() {
    bool ok = true;
    { vector<vector<int>> g{{1,1,1,1},{1,2,2,1},{1,2,2,1},{1,1,1,1}}; ok &= Solution().isPrintable(g) == true; }
    { vector<vector<int>> g{{1,1,1,1},{1,1,3,3},{1,1,3,4},{5,5,1,4}}; ok &= Solution().isPrintable(g) == true; }
    { vector<vector<int>> g{{1,2,1},{2,1,2},{1,2,1}}; ok &= Solution().isPrintable(g) == false; }
    if (!ok) { cout << "FAIL 1591 examples\n"; return 0; }
    mt19937 rng(83); int yes = 0;
    for (int it = 0; it < 600; it++) {
        int m = 1 + rng() % 4, n = 1 + rng() % 4; vector<vector<int>> g(m, vector<int>(n));
        if (rng() % 2) { for (auto &r : g) for (auto &x : r) x = 1 + rng() % 4; }
        else {   // build a printable-ish grid by stamping rectangles
            for (int s = 0; s < 4; s++) { int t = rng() % m, b = rng() % m, l = rng() % n, r = rng() % n; if (t > b) swap(t, b); if (l > r) swap(l, r); int col = 1 + s; for (int i = t; i <= b; i++) for (int j = l; j <= r; j++) g[i][j] = col; }
            for (auto &r : g) for (auto &x : r) if (!x) x = 6;
        }
        bool e = brute(g); yes += e;
        if (Solution().isPrintable(g) != e) { cout << "FAIL 1591 brute\n"; return 0; }
    }
    if (yes < 50) { cout << "FAIL 1591 too few printable cases\n"; return 0; }
    cout << "OK 1591\n";
}
