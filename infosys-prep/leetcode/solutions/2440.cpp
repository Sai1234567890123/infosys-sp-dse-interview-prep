// LC 2440 Create Components With Same Value
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int componentValue(vector<int>& nums, vector<vector<int>>& edges) {
        int n = nums.size();
        vector<vector<int>> adj(n);
        for (auto& e : edges) { adj[e[0]].push_back(e[1]); adj[e[1]].push_back(e[0]); }
        vector<int> order, par(n, -1);                   // BFS order: parents before children
        vector<bool> seen(n, false);
        order.push_back(0); seen[0] = true;
        for (size_t h = 0; h < order.size(); h++)
            for (int v : adj[order[h]]) if (!seen[v]) { seen[v] = true; par[v] = order[h]; order.push_back(v); }
        int total = accumulate(nums.begin(), nums.end(), 0);
        int mx = *max_element(nums.begin(), nums.end());
        for (int c = total / mx; c >= 1; c--) {          // c components, each worth total/c >= max value
            if (total % c) continue;
            int target = total / c;
            vector<int> sub(nums.begin(), nums.end());   // value of the still-attached part of each subtree
            bool good = true;
            for (int k = n - 1; k >= 0 && good; k--) {   // children before parents
                int v = order[k];
                if (sub[v] > target) good = false;       // too big and cannot shrink
                else if (sub[v] == target) continue;     // cut the edge above v (or v is the root)
                else if (v != 0) sub[par[v]] += sub[v];  // must stay attached to its parent
                else good = false;                       // root piece is smaller than target
            }
            if (good) return c - 1;                      // c components need c-1 cuts
        }
        return 0;
    }
};
// ---- tests ----
int brute(vector<int> nums, vector<vector<int>> edges) {
    int n = nums.size(), E = edges.size(), best = 0;
    for (int mask = 0; mask < (1 << E); mask++) {     // mask = deleted edges
        vector<int> p(n); iota(p.begin(), p.end(), 0);
        function<int(int)> f = [&](int x) { return p[x] == x ? x : p[x] = f(p[x]); };
        for (int i = 0; i < E; i++) if (!(mask >> i & 1)) p[f(edges[i][0])] = f(edges[i][1]);
        map<int, int> sums; for (int v = 0; v < n; v++) sums[f(v)] += nums[v];
        set<int> vals; for (auto& [r, s] : sums) vals.insert(s);
        if (vals.size() == 1) best = max(best, __builtin_popcount(mask));
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{6,2,2,2,6}; vector<vector<int>> e{{0,1},{1,2},{1,3},{3,4}}; ok &= Solution().componentValue(a, e) == 2; }
    { vector<int> a{2}; vector<vector<int>> e; ok &= Solution().componentValue(a, e) == 0; }
    mt19937 rng(18);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 10; vector<int> a(n); for (auto& x : a) x = 1 + rng() % 3;
        vector<vector<int>> e; for (int v = 1; v < n; v++) e.push_back({(int)(rng() % v), v});
        // relabel so node 0 is not always the root of the generator
        vector<int> perm(n); iota(perm.begin(), perm.end(), 0); shuffle(perm.begin(), perm.end(), rng);
        for (auto& x : e) { x[0] = perm[x[0]]; x[1] = perm[x[1]]; }
        if (Solution().componentValue(a, e) != brute(a, e)) ok = false;
    }
    cout << (ok ? "OK 2440" : "FAIL 2440") << "\n";
}
