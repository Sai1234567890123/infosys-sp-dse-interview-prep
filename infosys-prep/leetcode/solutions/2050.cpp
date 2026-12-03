// LC 2050 Parallel Courses III
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumTime(int n, vector<vector<int>>& relations, vector<int>& time) {
        vector<vector<int>> g(n);
        vector<int> indeg(n, 0), finish(n, 0);
        for (auto& r : relations) { g[r[0] - 1].push_back(r[1] - 1); indeg[r[1] - 1]++; }
        queue<int> q;
        for (int i = 0; i < n; i++) if (indeg[i] == 0) q.push(i);
        vector<int> start(n, 0);                        // earliest start = max finish of prerequisites
        int ans = 0;
        while (!q.empty()) {                            // Kahn's topological order
            int v = q.front(); q.pop();
            finish[v] = start[v] + time[v];
            ans = max(ans, finish[v]);
            for (int u : g[v]) {
                start[u] = max(start[u], finish[v]);
                if (--indeg[u] == 0) q.push(u);
            }
        }
        return ans;
    }
};
// ---- tests ----
int main() {
    bool ok = true; Solution s;
    vector<vector<int>> a = {{1,3},{2,3}}; vector<int> ta = {3,2,5}; ok &= s.minimumTime(3, a, ta) == 8;
    vector<vector<int>> b = {{1,5},{2,5},{3,5},{3,4},{4,5}}; vector<int> tb = {1,2,3,4,5}; ok &= s.minimumTime(5, b, tb) == 12;
    cout << (ok ? "OK 2050" : "FAIL 2050") << endl;
}
