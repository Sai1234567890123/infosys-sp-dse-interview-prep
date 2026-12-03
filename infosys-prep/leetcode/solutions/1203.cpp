// LC 1203 Sort Items by Groups Respecting Dependencies
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // Kahn's algorithm on nodes 0..k-1; returns an empty list if there is a cycle
    vector<int> topo(int k, vector<vector<int>>& out, vector<int>& indeg) {
        queue<int> q; vector<int> order;
        for (int v = 0; v < k; v++) if (indeg[v] == 0) q.push(v);
        while (!q.empty()) {
            int u = q.front(); q.pop(); order.push_back(u);
            for (int v : out[u]) if (--indeg[v] == 0) q.push(v);
        }
        if ((int)order.size() != k) order.clear();
        return order;
    }
public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        for (int i = 0; i < n; i++) if (group[i] == -1) group[i] = m++;   // lone item = its own group
        vector<vector<int>> itemOut(n), groupOut(m);
        vector<int> itemIn(n, 0), groupIn(m, 0);
        for (int i = 0; i < n; i++)
            for (int b : beforeItems[i]) {
                itemOut[b].push_back(i); itemIn[i]++;                    // item edge b -> i
                if (group[b] != group[i]) {                               // dependency between groups
                    groupOut[group[b]].push_back(group[i]); groupIn[group[i]]++;
                }
            }
        vector<int> itemOrder = topo(n, itemOut, itemIn);
        vector<int> groupOrder = topo(m, groupOut, groupIn);
        if (itemOrder.empty() || groupOrder.empty()) return {};
        // bucket items by group, keeping the global item order inside each group
        vector<vector<int>> members(m);
        for (int it : itemOrder) members[group[it]].push_back(it);
        vector<int> res;
        for (int g : groupOrder) for (int it : members[g]) res.push_back(it);
        return res;
    }
};
// ---- tests ----
bool validOrder(int n, const vector<int>& grp, const vector<vector<int>>& before, const vector<int>& r) {
    if ((int)r.size() != n) return false;
    vector<int> pos(n, -1); for (int i = 0; i < n; i++) { if (r[i] < 0 || r[i] >= n || pos[r[i]] != -1) return false; pos[r[i]] = i; }
    for (int i = 0; i < n; i++) for (int b : before[i]) if (pos[b] > pos[i]) return false;
    // items of the same group (not -1) must be contiguous
    map<int, vector<int>> ps; for (int i = 0; i < n; i++) if (grp[i] != -1) ps[grp[i]].push_back(pos[i]);
    for (auto &[g, v] : ps) { sort(v.begin(), v.end()); if (v.back() - v.front() + 1 != (int)v.size()) return false; }
    return true;
}
bool existsBrute(int n, const vector<int>& grp, const vector<vector<int>>& before) {
    vector<int> p(n); iota(p.begin(), p.end(), 0);
    do { if (validOrder(n, grp, before, p)) return true; } while (next_permutation(p.begin(), p.end()));
    return false;
}
int main() {
    bool ok = true;
    {
        vector<int> g{-1,-1,1,0,0,1,0,-1}; vector<vector<int>> b{{},{6},{5},{6},{3,6},{},{},{}};
        vector<int> g2 = g; auto r = Solution().sortItems(8, 2, g2, b);
        if (!validOrder(8, g, b, r)) { ok = false; cout << "ex1 invalid\n"; }
    }
    {
        vector<int> g{-1,-1,1,0,0,1,0,-1}; vector<vector<int>> b{{},{6},{5},{6},{3},{},{4},{}};
        auto r = Solution().sortItems(8, 2, g, b);
        if (!r.empty()) { ok = false; cout << "ex2 should be empty\n"; }
    }
    mt19937 rng(101);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 1 + rng() % 6, m = 1 + rng() % n; vector<int> g(n); for (auto &x : g) x = (int)(rng() % (m + 1)) - 1;
        vector<vector<int>> b(n);
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) if (i != j && rng() % 5 == 0) b[i].push_back(j);
        vector<int> g2 = g; auto r = Solution().sortItems(n, m, g2, b);
        bool ex = existsBrute(n, g, b);
        if (ex != !r.empty() || (ex && !validOrder(n, g, b, r))) { ok = false; cout << "random mismatch\n"; }
    }
    cout << (ok ? "OK 1203" : "FAIL 1203") << "\n";
}
