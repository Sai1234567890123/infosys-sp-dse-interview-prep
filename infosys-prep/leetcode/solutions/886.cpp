// LC 886 Possible Bipartition
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool possibleBipartition(int n, vector<vector<int>>& dislikes) {
        vector<vector<int>> adj(n + 1);
        for (auto& d : dislikes) { adj[d[0]].push_back(d[1]); adj[d[1]].push_back(d[0]); }
        vector<int> color(n + 1, -1);
        for (int s = 1; s <= n; s++) {
            if (color[s] != -1) continue;
            color[s] = 0;                              // each component can start with either group
            queue<int> q; q.push(s);
            while (!q.empty()) {
                int u = q.front(); q.pop();
                for (int w : adj[u]) {
                    if (color[w] == -1) { color[w] = color[u] ^ 1; q.push(w); }   // forced into the other group
                    else if (color[w] == color[u]) return false;                   // odd cycle
                }
            }
        }
        return true;
    }
};
// ---- tests ----
int main() {
    Solution sol; bool ok = true;
    vector<vector<int>> d1 = {{1,2},{1,3},{2,4}}, d2 = {{1,2},{1,3},{2,3}};
    ok &= sol.possibleBipartition(4, d1) == true;
    ok &= sol.possibleBipartition(3, d2) == false;
    mt19937 rng(35);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 9 + 1; vector<vector<int>> d;
        for (int i = 1; i <= n; i++) for (int j = i + 1; j <= n; j++) if (rng() % 4 == 0) d.push_back({i, j});
        bool br = false;
        for (int m = 0; m < (1 << n) && !br; m++) { bool g = true; for (auto& x : d) if ((m >> (x[0]-1) & 1) == (m >> (x[1]-1) & 1)) g = false; br = g; }
        if (sol.possibleBipartition(n, d) != br) ok = false;
    }
    puts(ok ? "OK 886" : "FAIL 886");
}
