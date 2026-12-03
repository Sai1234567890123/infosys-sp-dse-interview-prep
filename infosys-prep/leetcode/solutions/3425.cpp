// LC 3425 Longest Special Path
#include <bits/stdc++.h>
using namespace std;
class Solution {
    vector<vector<pair<int,int>>> g;
    vector<int> val, lastDepth;     // lastDepth[v] = depth of the latest node on the root path with value v
    vector<int> pathDist;           // pathDist[d] = distance from root to the path node at depth d
    int bestLen = 0, bestNodes = 1;
    // top = smallest depth such that the path [top .. depth] has all-distinct values
    void dfs(int u, int parent, int depth, int dist, int top) {
        int prev = lastDepth[val[u]];
        top = max(top, prev + 1);                       // value repeated: window must start after it
        pathDist.push_back(dist);
        int len = dist - pathDist[top], nodes = depth - top + 1;
        if (len > bestLen || (len == bestLen && nodes < bestNodes)) { bestLen = len; bestNodes = nodes; }
        lastDepth[val[u]] = depth;
        for (auto [v, w] : g[u]) if (v != parent) dfs(v, u, depth + 1, dist + w, top);
        lastDepth[val[u]] = prev;                       // undo on the way back up
        pathDist.pop_back();
    }
public:
    vector<int> longestSpecialPath(vector<vector<int>>& edges, vector<int>& nums) {
        int n = nums.size();
        g.assign(n, {});
        for (auto& e : edges) { g[e[0]].push_back({e[1], e[2]}); g[e[1]].push_back({e[0], e[2]}); }
        val = nums;
        lastDepth.assign(*max_element(nums.begin(), nums.end()) + 1, -1);
        bestLen = 0; bestNodes = 1; pathDist.clear();
        dfs(0, -1, 0, 0, 0);
        return {bestLen, bestNodes};
    }
};
// ---- tests ----
vector<int> brute(vector<vector<int>>& edges, vector<int>& nums) {
    int n = nums.size(); vector<vector<pair<int,int>>> g(n); for (auto& e : edges) { g[e[0]].push_back({e[1], e[2]}); g[e[1]].push_back({e[0], e[2]}); }
    vector<int> par(n, -1), pw(n, 0), order = {0}; vector<bool> vis(n, false); vis[0] = true;
    for (size_t i = 0; i < order.size(); i++) for (auto [v, w] : g[order[i]]) if (!vis[v]) { vis[v] = true; par[v] = order[i]; pw[v] = w; order.push_back(v); }
    int bl = 0, bn = 1;
    for (int d = 0; d < n; d++) {   // walk up from every descendant d
        set<int> seen; int len = 0, cnt = 0;
        for (int a = d; a != -1; a = par[a]) {
            if (seen.count(nums[a])) break;
            seen.insert(nums[a]); cnt++;
            if (len > bl || (len == bl && cnt < bn)) { bl = len; bn = cnt; }
            len += pw[a];
        }
    }
    return {bl, bn};
}
int main() {
    bool ok = true;
    { vector<vector<int>> e = {{0,1,2},{1,2,3},{1,3,5},{1,4,4},{2,5,6}}; vector<int> a = {2,1,2,1,3,1}; if (Solution().longestSpecialPath(e, a) != vector<int>{6,2}) { ok = false; cout << "FAIL 3425 ex1\n"; } }
    { vector<vector<int>> e = {{1,0,8}}; vector<int> a = {2,2}; if (Solution().longestSpecialPath(e, a) != vector<int>{0,1}) { ok = false; cout << "FAIL 3425 ex2\n"; } }
    mt19937 rng(28);
    for (int t = 0; t < 400 && ok; t++) {
        int n = rng() % 12 + 2; vector<vector<int>> e; vector<int> a(n);
        for (int i = 1; i < n; i++) e.push_back({(int)(rng() % i), i, (int)(rng() % 5 + 1)});
        for (auto& x : a) x = rng() % 4;
        if (Solution().longestSpecialPath(e, a) != brute(e, a)) { ok = false; cout << "FAIL 3425 brute\n"; }
    }
    { int n = 50000; vector<vector<int>> e; vector<int> a(n); for (int i = 1; i < n; i++) e.push_back({i - 1, i, 1000}); for (int i = 0; i < n; i++) a[i] = i;
      auto r = Solution().longestSpecialPath(e, a); if (r != vector<int>{49999000, 50000}) { ok = false; cout << "FAIL 3425 chain\n"; } }
    if (ok) cout << "OK 3425\n";
}
