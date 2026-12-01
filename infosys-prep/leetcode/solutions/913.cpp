// LC 913 Cat and Mouse
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int catMouseGame(vector<vector<int>>& graph) {
        int n = graph.size();
        // res[m][c][t]: 0 draw, 1 mouse wins, 2 cat wins; t = 0 mouse to move, 1 cat to move
        vector<vector<array<int,2>>> res(n, vector<array<int,2>>(n, {0, 0}));
        vector<vector<array<int,2>>> deg(n, vector<array<int,2>>(n, {0, 0}));
        for (int m = 0; m < n; m++) for (int c = 0; c < n; c++) {
            deg[m][c][0] = graph[m].size();
            deg[m][c][1] = graph[c].size();
            for (int x : graph[c]) if (x == 0) deg[m][c][1]--;   // cat cannot enter the hole
        }
        queue<array<int,3>> q;
        for (int c = 1; c < n; c++) for (int t = 0; t < 2; t++) {
            res[0][c][t] = 1; q.push({0, c, t});                 // mouse in hole
            res[c][c][t] = 2; q.push({c, c, t});                 // cat caught mouse
        }
        while (!q.empty()) {                                     // retrograde BFS from known states
            auto [m, c, t] = q.front(); q.pop();
            int r = res[m][c][t];
            int pt = 1 - t;                                      // who moved into this state
            vector<int> prevs = (pt == 0) ? graph[m] : graph[c];
            for (int pv : prevs) {
                int pm = pt == 0 ? pv : m, pc = pt == 1 ? pv : c;
                if (pt == 1 && pc == 0) continue;
                if (res[pm][pc][pt]) continue;
                if ((pt == 0 && r == 1) || (pt == 1 && r == 2)) {
                    res[pm][pc][pt] = r; q.push({pm, pc, pt});   // mover can pick this winning move
                } else if (--deg[pm][pc][pt] == 0) {
                    res[pm][pc][pt] = r; q.push({pm, pc, pt});   // every move loses for the mover
                }
            }
        }
        return res[1][2][0];
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<vector<int>> g{{2,5},{3},{0,4,5},{1,4,5},{2,3},{0,2,3}}; ok &= Solution().catMouseGame(g) == 0; }
    { vector<vector<int>> g{{1,3},{0},{3},{0,2}}; ok &= Solution().catMouseGame(g) == 1; }
    cout << (ok ? "OK 913" : "FAIL 913") << "\n";
}
