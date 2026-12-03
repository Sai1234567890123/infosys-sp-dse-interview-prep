// LC 1697 Checking Existence of Edge Length Limited Paths
#include <bits/stdc++.h>
using namespace std;
class Solution {
    vector<int> parent;
    int find(int x) { return parent[x] == x ? x : parent[x] = find(parent[x]); }
public:
    vector<bool> distanceLimitedPathsExist(int n, vector<vector<int>>& edgeList, vector<vector<int>>& queries) {
        parent.resize(n);
        iota(parent.begin(), parent.end(), 0);
        sort(edgeList.begin(), edgeList.end(), [](auto& a, auto& b) { return a[2] < b[2]; });
        vector<int> qi(queries.size());
        iota(qi.begin(), qi.end(), 0);
        sort(qi.begin(), qi.end(), [&](int a, int b) { return queries[a][2] < queries[b][2]; });  // offline by limit
        vector<bool> ans(queries.size());
        size_t e = 0;
        for (int id : qi) {
            int limit = queries[id][2];
            // add every edge strictly shorter than this limit (limits only grow, so never undo)
            while (e < edgeList.size() && edgeList[e][2] < limit) {
                parent[find(edgeList[e][0])] = find(edgeList[e][1]);
                e++;
            }
            ans[id] = find(queries[id][0]) == find(queries[id][1]);
        }
        return ans;
    }
};
// ---- tests ----
vector<bool> brute(int n, vector<vector<int>>& E, vector<vector<int>>& Q) {
    vector<bool> r;
    for (auto& q : Q) {
        vector<int> vis(n, 0); vis[q[0]] = 1; queue<int> qu; qu.push(q[0]);
        while (!qu.empty()) { int u = qu.front(); qu.pop(); for (auto& e : E) if (e[2] < q[2]) {
            int v = e[0] == u ? e[1] : e[1] == u ? e[0] : -1; if (v >= 0 && !vis[v]) { vis[v] = 1; qu.push(v); } } }
        r.push_back(vis[q[1]]);
    }
    return r;
}
int main() {
    bool ok = true;
    { vector<vector<int>> e{{0,1,2},{1,2,4},{2,0,8},{1,0,16}}, q{{0,1,2},{0,2,5}}; ok &= Solution().distanceLimitedPathsExist(3, e, q) == vector<bool>({false,true}); }
    { vector<vector<int>> e{{0,1,10},{1,2,5},{2,3,9},{3,4,13}}, q{{0,4,14},{1,4,13}}; ok &= Solution().distanceLimitedPathsExist(5, e, q) == vector<bool>({true,false}); }
    mt19937 rng(67);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 2 + rng() % 7, m = 1 + rng() % 12, qn = 1 + rng() % 8; vector<vector<int>> e, q;
        for (int i = 0; i < m; i++) { int a = rng() % n, b = rng() % n; if (a == b) b = (a + 1) % n; e.push_back({a, b, 1 + (int)(rng() % 10)}); }
        for (int i = 0; i < qn; i++) { int a = rng() % n, b = rng() % n; if (a == b) b = (a + 1) % n; q.push_back({a, b, 1 + (int)(rng() % 11)}); }
        auto want = brute(n, e, q);
        if (Solution().distanceLimitedPathsExist(n, e, q) != want) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 1697" : "FAIL 1697") << "\n";
}
