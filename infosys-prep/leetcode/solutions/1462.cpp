// LC 1462 Course Schedule IV
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<bool> checkIfPrerequisite(int numCourses, vector<vector<int>>& prerequisites, vector<vector<int>>& queries) {
        int n = numCourses;
        vector<vector<bool>> reach(n, vector<bool>(n, false));   // reach[a][b]: a is a prerequisite of b
        for (auto& p : prerequisites) reach[p[0]][p[1]] = true;
        // Floyd-Warshall transitive closure: a -> mid -> b means a -> b
        for (int mid = 0; mid < n; mid++)
            for (int a = 0; a < n; a++)
                if (reach[a][mid])
                    for (int b = 0; b < n; b++)
                        if (reach[mid][b]) reach[a][b] = true;
        vector<bool> ans;
        for (auto& q : queries) ans.push_back(reach[q[0]][q[1]]);   // each query is O(1)
        return ans;
    }
};
// ---- tests ----
bool dfsReach(const vector<vector<int>>& adj, int u, int t, vector<int>& vis) {
    if (u == t) return true;
    vis[u] = 1;
    for (int v : adj[u]) if (!vis[v] && dfsReach(adj, v, t, vis)) return true;
    return false;
}
int main() {
    bool ok = true;
    { vector<vector<int>> p{{1,0}}, q{{0,1},{1,0}}; ok &= Solution().checkIfPrerequisite(2, p, q) == vector<bool>({false, true}); }
    { vector<vector<int>> p{}, q{{1,0},{0,1}}; ok &= Solution().checkIfPrerequisite(2, p, q) == vector<bool>({false, false}); }
    { vector<vector<int>> p{{1,2},{1,0},{2,0}}, q{{1,0},{1,2}}; ok &= Solution().checkIfPrerequisite(3, p, q) == vector<bool>({true, true}); }
    mt19937 rng(101);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 2 + rng() % 7; vector<int> order(n); iota(order.begin(), order.end(), 0); shuffle(order.begin(), order.end(), rng);
        vector<vector<int>> p, q, adj(n);
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) if (rng() % 3 == 0) { p.push_back({order[i], order[j]}); adj[order[i]].push_back(order[j]); }   // acyclic
        vector<bool> want;
        for (int t = 0; t < 10; t++) { int u = rng() % n, v = rng() % n; if (u == v) continue; q.push_back({u, v}); vector<int> vis(n, 0); want.push_back(dfsReach(adj, u, v, vis)); }
        if (Solution().checkIfPrerequisite(n, p, q) != want) ok = false;
    }
    cout << (ok ? "OK 1462" : "FAIL 1462") << "\n";
}
