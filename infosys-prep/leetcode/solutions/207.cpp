// LC 207 Course Schedule
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool canFinish(int numCourses, vector<vector<int>>& prerequisites) {
        vector<vector<int>> adj(numCourses);
        vector<int> indeg(numCourses, 0);
        for (auto& p : prerequisites) {           // edge b -> a: take b before a
            adj[p[1]].push_back(p[0]);
            indeg[p[0]]++;
        }
        queue<int> q;
        for (int i = 0; i < numCourses; i++) if (indeg[i] == 0) q.push(i);
        int taken = 0;
        while (!q.empty()) {                      // Kahn's algorithm
            int u = q.front(); q.pop(); taken++;
            for (int v : adj[u]) if (--indeg[v] == 0) q.push(v);
        }
        return taken == numCourses;               // leftovers sit on a cycle
    }
};
// ---- tests ----
bool brute(int n, const vector<vector<int>>& pr) {
    vector<vector<bool>> r(n, vector<bool>(n, false));
    for (auto& p : pr) r[p[1]][p[0]] = true;
    for (int k = 0; k < n; k++) for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) if (r[i][k] && r[k][j]) r[i][j] = true;
    for (int i = 0; i < n; i++) if (r[i][i]) return false;
    return true;
}
int main() {
    Solution sol; bool ok = true;
    vector<vector<int>> a = {{1,0}}, b = {{1,0},{0,1}};
    ok &= sol.canFinish(2, a) == true;
    ok &= sol.canFinish(2, b) == false;
    mt19937 rng(79);
    for (int t = 0; t < 400 && ok; t++) {
        int n = rng() % 6 + 1, m = rng() % 8; set<pair<int,int>> s;
        for (int i = 0; i < m; i++) { int x = rng() % n, y = rng() % n; if (x != y) s.insert({x, y}); }
        vector<vector<int>> pr; for (auto [x, y] : s) pr.push_back({x, y});
        if (sol.canFinish(n, pr) != brute(n, pr)) ok = false;
    }
    puts(ok ? "OK 207" : "FAIL 207");
}
