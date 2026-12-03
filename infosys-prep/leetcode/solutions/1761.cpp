// LC 1761 Minimum Degree of a Connected Trio in a Graph
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minTrioDegree(int n, vector<vector<int>>& edges) {
        vector<vector<char>> adj(n + 1, vector<char>(n + 1, 0));
        vector<int> deg(n + 1, 0);
        for (auto &e : edges) { adj[e[0]][e[1]] = adj[e[1]][e[0]] = 1; deg[e[0]]++; deg[e[1]]++; }
        int best = INT_MAX;
        for (int a = 1; a <= n; a++)
            for (int b = a + 1; b <= n; b++) if (adj[a][b])
                for (int c = b + 1; c <= n; c++) if (adj[a][c] && adj[b][c])
                    best = min(best, deg[a] + deg[b] + deg[c] - 6);   // the 3 inner edges are counted twice each
        return best == INT_MAX ? -1 : best;
    }
};
// ---- tests ----
int brute(int n, const vector<vector<int>>& e) {
    set<pair<int,int>> s; for (auto &x : e) { s.insert({x[0], x[1]}); s.insert({x[1], x[0]}); }
    int best = -1;
    for (int a = 1; a <= n; a++) for (int b = 1; b <= n; b++) for (int c = 1; c <= n; c++) {
        if (a == b || b == c || a == c) continue;
        if (!s.count({a,b}) || !s.count({b,c}) || !s.count({a,c})) continue;
        int d = 0;
        for (auto &x : e) { bool in0 = x[0]==a||x[0]==b||x[0]==c, in1 = x[1]==a||x[1]==b||x[1]==c; if (in0 != in1) d++; }
        if (best == -1 || d < best) best = d;
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<vector<int>> e{{1,2},{1,3},{3,2},{4,1},{5,2},{3,6}}; ok &= Solution().minTrioDegree(6, e) == 3; }
    { vector<vector<int>> e{{1,3},{4,1},{4,3},{2,5},{5,6},{6,7},{7,5},{2,6}}; ok &= Solution().minTrioDegree(7, e) == 0; }
    if (!ok) cout << "FAIL 1761 example\n";
    mt19937 rng(13);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 2 + rng() % 7; vector<vector<int>> e;
        for (int a = 1; a <= n; a++) for (int b = a + 1; b <= n; b++) if (rng() % 2) e.push_back({a, b});
        if (e.empty()) e.push_back({1, 2});
        if (Solution().minTrioDegree(n, e) != brute(n, e)) { ok = false; cout << "FAIL 1761 brute\n"; }
    }
    if (ok) cout << "OK 1761\n";
}
