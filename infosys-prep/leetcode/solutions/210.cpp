// LC 210 Course Schedule II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> findOrder(int numCourses, vector<vector<int>>& prerequisites) {
        vector<vector<int>> adj(numCourses);
        vector<int> indeg(numCourses, 0);
        for (auto& p : prerequisites) {           // b must come before a
            adj[p[1]].push_back(p[0]);
            indeg[p[0]]++;
        }
        queue<int> q;
        for (int i = 0; i < numCourses; i++) if (indeg[i] == 0) q.push(i);
        vector<int> order;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            order.push_back(u);                   // all of u's prerequisites are already placed
            for (int v : adj[u]) if (--indeg[v] == 0) q.push(v);
        }
        if ((int)order.size() < numCourses) return {};   // cycle
        return order;
    }
};
// ---- tests ----
bool feasible(int n, const vector<vector<int>>& pr) {
    vector<vector<bool>> r(n, vector<bool>(n, false));
    for (auto& p : pr) r[p[1]][p[0]] = true;
    for (int k = 0; k < n; k++) for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) if (r[i][k] && r[k][j]) r[i][j] = true;
    for (int i = 0; i < n; i++) if (r[i][i]) return false;
    return true;
}
bool validOrder(int n, const vector<vector<int>>& pr, const vector<int>& o) {
    if ((int)o.size() != n) return false;
    vector<int> pos(n, -1); for (int i = 0; i < n; i++) { if (o[i] < 0 || o[i] >= n || pos[o[i]] >= 0) return false; pos[o[i]] = i; }
    for (auto& p : pr) if (pos[p[1]] > pos[p[0]]) return false;
    return true;
}
bool check(int n, vector<vector<int>> pr, Solution& sol) {
    auto o = sol.findOrder(n, pr);
    return feasible(n, pr) ? validOrder(n, pr, o) : o.empty();
}
int main() {
    Solution sol; bool ok = true;
    vector<vector<int>> a = {{1,0}}, b = {{1,0},{2,0},{3,1},{3,2}}, c = {};
    ok &= sol.findOrder(2, a) == vector<int>({0,1});
    ok &= check(4, b, sol);
    ok &= sol.findOrder(1, c) == vector<int>({0});
    mt19937 rng(83);
    for (int t = 0; t < 400 && ok; t++) {
        int n = rng() % 6 + 1, m = rng() % 8; set<pair<int,int>> s;
        for (int i = 0; i < m; i++) { int x = rng() % n, y = rng() % n; if (x != y) s.insert({x, y}); }
        vector<vector<int>> pr; for (auto [x, y] : s) pr.push_back({x, y});
        if (!check(n, pr, sol)) ok = false;
    }
    puts(ok ? "OK 210" : "FAIL 210");
}
