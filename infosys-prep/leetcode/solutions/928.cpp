// LC 928 Minimize Malware Spread II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minMalwareSpread(vector<vector<int>>& graph, vector<int>& initial) {
        int n = graph.size();
        vector<bool> isInit(n, false);
        for (int u : initial) isInit[u] = true;
        // For each infected node u, find the clean nodes it reaches WITHOUT passing through
        // another infected node. A clean node reached by exactly one infected node is saved
        // when that node is removed; if two or more reach it, it gets infected anyway.
        vector<int> reachedBy(n, 0), lastSrc(n, -1);
        for (int u : initial) {
            vector<bool> vis(n, false);
            vector<int> st = {u};
            vis[u] = true;
            while (!st.empty()) {
                int x = st.back(); st.pop_back();
                for (int y = 0; y < n; y++)
                    if (graph[x][y] && !vis[y] && !isInit[y]) {
                        vis[y] = true; st.push_back(y);
                        reachedBy[y]++; lastSrc[y] = u;
                    }
            }
        }
        vector<int> saved(n, 0);
        for (int v = 0; v < n; v++) if (!isInit[v] && reachedBy[v] == 1) saved[lastSrc[v]]++;
        int best = -1;
        for (int u : initial)
            if (best == -1 || saved[u] > saved[best] || (saved[u] == saved[best] && u < best)) best = u;
        return best;
    }
};
// ---- tests ----
int brute(vector<vector<int>>& g, vector<int>& init) { // remove each candidate and simulate
    int n = g.size(), bestNode = -1, bestM = INT_MAX;
    vector<int> cand = init; sort(cand.begin(), cand.end());
    for (int r : cand) {
        vector<bool> inf(n, false); vector<int> st;
        for (int u : init) if (u != r) { inf[u] = true; st.push_back(u); }
        while (!st.empty()) { int x = st.back(); st.pop_back(); for (int y = 0; y < n; y++) if (y != r && g[x][y] && !inf[y]) { inf[y] = true; st.push_back(y); } }
        int M = count(inf.begin(), inf.end(), true);
        if (M < bestM) { bestM = M; bestNode = r; }
    }
    return bestNode;
}
int main() {
    bool ok = true;
    vector<vector<vector<int>>> G = {{{1,1,0},{1,1,0},{0,0,1}}, {{1,1,0},{1,1,1},{0,1,1}}, {{1,1,0,0},{1,1,1,0},{0,1,1,1},{0,0,1,1}}};
    vector<vector<int>> I = {{0,1},{0,1},{0,1}}; vector<int> out = {0, 1, 1};
    for (int i = 0; i < 3; i++) if (Solution().minMalwareSpread(G[i], I[i]) != out[i]) { ok = false; cout << "FAIL 928 ex" << i + 1 << "\n"; }
    mt19937 rng(37);
    for (int t = 0; t < 400 && ok; t++) {
        int n = rng() % 9 + 2; vector<vector<int>> g(n, vector<int>(n, 0));
        for (int i = 0; i < n; i++) { g[i][i] = 1; for (int j = i + 1; j < n; j++) if (rng() % 4 == 0) g[i][j] = g[j][i] = 1; }
        vector<int> p(n); iota(p.begin(), p.end(), 0); shuffle(p.begin(), p.end(), rng);
        vector<int> init(p.begin(), p.begin() + (rng() % (n - 1) + 1));
        if (Solution().minMalwareSpread(g, init) != brute(g, init)) { ok = false; cout << "FAIL 928 brute\n"; }
    }
    if (ok) cout << "OK 928\n";
}
