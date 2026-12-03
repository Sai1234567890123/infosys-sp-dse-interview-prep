// LC 3243 Shortest Distance After Road Addition Queries I
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> shortestDistanceAfterQueries(int n, vector<vector<int>>& queries) {
        vector<vector<int>> g(n);
        for (int i = 0; i + 1 < n; i++) g[i].push_back(i + 1);   // initial chain
        vector<int> ans;
        for (auto& q : queries) {
            g[q[0]].push_back(q[1]);
            // unweighted graph: plain BFS from 0 after every query
            vector<int> dist(n, -1); dist[0] = 0;
            queue<int> bq; bq.push(0);
            while (!bq.empty()) {
                int v = bq.front(); bq.pop();
                for (int u : g[v]) if (dist[u] < 0) { dist[u] = dist[v] + 1; bq.push(u); }
            }
            ans.push_back(dist[n - 1]);
        }
        return ans;
    }
};
// ---- tests ----
// brute: all edges go forward, so a left-to-right DP over cities gives the distances
vector<int> brute(int n, vector<vector<int>>& qs) {
    vector<vector<int>> in(n); vector<int> res;
    for (int i = 1; i < n; i++) in[i].push_back(i - 1);
    for (auto& q : qs) {
        in[q[1]].push_back(q[0]);
        vector<int> d(n, 1e9); d[0] = 0;
        for (int v = 1; v < n; v++) for (int u : in[v]) d[v] = min(d[v], d[u] + 1);
        res.push_back(d[n - 1]);
    }
    return res;
}
int main() {
    bool ok = true;
    { Solution s; vector<vector<int>> q = {{2,4},{0,2},{0,4}}; if (s.shortestDistanceAfterQueries(5, q) != vector<int>{3,2,1}) { ok = false; cout << "FAIL 3243 ex1\n"; } }
    { Solution s; vector<vector<int>> q = {{0,3},{0,2}}; if (s.shortestDistanceAfterQueries(4, q) != vector<int>{1,1}) { ok = false; cout << "FAIL 3243 ex2\n"; } }
    mt19937 rng(3243);
    for (int it = 0; it < 400 && ok; it++) {
        int n = rng() % 9 + 3; set<pair<int,int>> used; vector<vector<int>> q;
        int k = rng() % 10 + 1;
        for (int j = 0; j < k * 3 && (int)q.size() < k; j++) {
            int u = rng() % n, v = rng() % n; if (u > v) swap(u, v);
            if (v - u <= 1 || used.count({u, v})) continue;
            used.insert({u, v}); q.push_back({u, v});
        }
        if (q.empty()) continue;
        Solution s; if (s.shortestDistanceAfterQueries(n, q) != brute(n, q)) { ok = false; cout << "FAIL 3243 brute\n"; }
    }
    if (ok) cout << "OK 3243\n";
}
