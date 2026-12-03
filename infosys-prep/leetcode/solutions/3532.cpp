// LC 3532 Path Existence Queries in a Graph I
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<bool> pathExistenceQueries(int n, vector<int>& nums, int maxDiff, vector<vector<int>>& queries) {
        // nums is sorted, so i and i+1 are joined iff their gap <= maxDiff,
        // and a gap > maxDiff cuts the line into separate components
        vector<int> comp(n, 0);
        for (int i = 1; i < n; i++)
            comp[i] = comp[i - 1] + (nums[i] - nums[i - 1] > maxDiff ? 1 : 0);
        vector<bool> ans;
        for (auto& q : queries) ans.push_back(comp[q[0]] == comp[q[1]]);
        return ans;
    }
};
// ---- tests ----
vector<bool> brute(int n, const vector<int>& a, int md, const vector<vector<int>>& qs) {
    vector<bool> res;
    for (auto &q : qs) {
        vector<bool> vis(n, false); queue<int> bq; bq.push(q[0]); vis[q[0]] = true;
        while (!bq.empty()) { int u = bq.front(); bq.pop(); for (int v = 0; v < n; v++) if (!vis[v] && abs(a[u] - a[v]) <= md) { vis[v] = true; bq.push(v); } }
        res.push_back(vis[q[1]]);
    }
    return res;
}
int main() {
    bool ok = true;
    { vector<int> a{1,3}; vector<vector<int>> q{{0,0},{0,1}}; ok &= Solution().pathExistenceQueries(2, a, 1, q) == vector<bool>{true,false}; }
    { vector<int> a{2,5,6,8}; vector<vector<int>> q{{0,1},{0,2},{1,3},{2,3}}; ok &= Solution().pathExistenceQueries(4, a, 2, q) == vector<bool>{false,false,true,true}; }
    mt19937 rng(73);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 8, md = rng() % 4; vector<int> a(n); for (auto &x : a) x = rng() % 15; sort(a.begin(), a.end());
        vector<vector<int>> q; for (int i = 0; i < 6; i++) q.push_back({(int)(rng() % n), (int)(rng() % n)});
        if (Solution().pathExistenceQueries(n, a, md, q) != brute(n, a, md, q)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 3532" : "FAIL 3532") << "\n";
}
