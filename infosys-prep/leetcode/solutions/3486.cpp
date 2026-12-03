// LC 3486 Longest Special Path II
#include <bits/stdc++.h>
using namespace std;
class Solution {
    vector<vector<pair<int,int>>> g;
    vector<int> val, lastDepth, dist;                // lastDepth[v]: deepest depth on the current path holding value v
    int bestLen = -1, bestNodes = 0;
    // top1 >= top2: the two largest "previous occurrence" depths of repeated values on the path.
    // A window may contain at most one repeated pair, so it must start after top2.
    void dfs(int u, int parent, int depth, int top1, int top2) {
        int prev = lastDepth[val[u]];
        if (prev > top1) { top2 = top1; top1 = prev; }
        else if (prev > top2) top2 = prev;
        int start = top2 + 1;                         // highest allowed ancestor depth
        int len = dist[depth] - dist[start], nodes = depth - start + 1;
        if (len > bestLen || (len == bestLen && nodes < bestNodes)) { bestLen = len; bestNodes = nodes; }
        lastDepth[val[u]] = depth;
        for (auto [v, w] : g[u]) {
            if (v == parent) continue;
            dist[depth + 1] = dist[depth] + w;        // prefix distance from the root along the path
            dfs(v, u, depth + 1, top1, top2);
        }
        lastDepth[val[u]] = prev;                     // backtrack
    }
public:
    vector<int> longestSpecialPath(vector<vector<int>>& edges, vector<int>& nums) {
        int n = nums.size();
        g.assign(n, {});
        for (auto& e : edges) { g[e[0]].push_back({e[1], e[2]}); g[e[1]].push_back({e[0], e[2]}); }
        val = nums;
        lastDepth.assign(*max_element(nums.begin(), nums.end()) + 1, -1);
        dist.assign(n + 1, 0);
        dfs(0, -1, 0, -1, -1);
        return {bestLen, bestNodes};
    }
};
// ---- tests ----
vector<int> brute(int n, vector<vector<int>>& edges, vector<int>& nums) {
    vector<vector<pair<int,int>>> g(n);
    for (auto& e : edges) { g[e[0]].push_back({e[1], e[2]}); g[e[1]].push_back({e[0], e[2]}); }
    vector<int> par(n, -1), pw(n, 0), order = {0}; vector<bool> seen(n, false); seen[0] = true;
    for (size_t i = 0; i < order.size(); i++) for (auto [v, w] : g[order[i]]) if (!seen[v]) { seen[v] = true; par[v] = order[i]; pw[v] = w; order.push_back(v); }
    int bl = -1, bn = 0;
    for (int d = 0; d < n; d++) {
        map<int, int> cnt; int nodes = 0;
        for (int a = d; a != -1; a = par[a]) {
            cnt[nums[a]]++; nodes++;
            int twice = 0; bool ok = true;
            for (auto& [x, c] : cnt) { if (c > 2) ok = false; if (c == 2) twice++; }
            if (!ok || twice > 1) break;
            int L = 0; for (int b = d; b != a; b = par[b]) L += pw[b];
            if (L > bl || (L == bl && nodes < bn)) { bl = L; bn = nodes; }
        }
    }
    return {bl, bn};
}
int main() {
    bool good = true;
    auto check = [&](vector<vector<int>> e, vector<int> nums, vector<int> exp) {
        auto got = Solution().longestSpecialPath(e, nums);
        if (got != exp) { good = false; printf("FAIL 3486 got [%d,%d] exp [%d,%d]\n", got[0], got[1], exp[0], exp[1]); }
    };
    check({{0,1,1},{1,2,3},{1,3,1},{2,4,6},{4,7,2},{3,5,2},{3,6,5},{6,8,3}}, {1,1,0,3,1,2,1,1,0}, {9,3});
    check({{1,0,3},{0,2,4},{0,3,5}}, {1,1,0,2}, {5,2});
    mt19937 rng(48);
    for (int t = 0; t < 400 && good; t++) {
        int n = 2 + rng() % 9;
        vector<vector<int>> e; vector<int> nums(n);
        for (int i = 1; i < n; i++) { int p = rng() % i; if (rng() % 2) e.push_back({p, i, 1 + (int)(rng() % 5)}); else e.push_back({i, p, 1 + (int)(rng() % 5)}); }
        for (auto& x : nums) x = rng() % 4;
        check(e, nums, brute(n, e, nums));
    }
    {   // deep path (chain of 50000 nodes) must not crash
        int n = 50000; vector<vector<int>> e; vector<int> nums(n);
        for (int i = 1; i < n; i++) e.push_back({i - 1, i, 1});
        for (int i = 0; i < n; i++) nums[i] = i;
        auto got = Solution().longestSpecialPath(e, nums);
        if (got != vector<int>{n - 1, n}) { good = false; puts("FAIL 3486 chain"); }
    }
    if (good) puts("OK 3486");
}
