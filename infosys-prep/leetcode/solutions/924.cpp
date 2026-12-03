// LC 924 Minimize Malware Spread
#include <bits/stdc++.h>
using namespace std;
class Solution {
    vector<int> par, sz;
    int find(int x) { while (par[x] != x) x = par[x] = par[par[x]]; return x; }
    void unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return;
        if (sz[a] < sz[b]) swap(a, b);
        par[b] = a; sz[a] += sz[b];
    }
public:
    int minMalwareSpread(vector<vector<int>>& graph, vector<int>& initial) {
        int n = graph.size();
        par.resize(n); sz.assign(n, 1);
        iota(par.begin(), par.end(), 0);
        for (int i = 0; i < n; i++)
            for (int j = i + 1; j < n; j++)
                if (graph[i][j]) unite(i, j);
        vector<int> infectedIn(n, 0);                  // initial nodes per component root
        for (int v : initial) infectedIn[find(v)]++;
        int best = -1, bestSaved = -1;
        for (int v : initial) {
            int root = find(v);
            // removing v only helps if v is the ONLY initial node in its component
            int saved = infectedIn[root] == 1 ? sz[root] : 0;
            if (saved > bestSaved || (saved == bestSaved && v < best)) { bestSaved = saved; best = v; }
        }
        return best;
    }
};
// ---- tests ----
int brute(vector<vector<int>>& g, vector<int>& init) {
    int n = g.size(), best = -1, bestM = INT_MAX;
    vector<int> s = init; sort(s.begin(), s.end());
    for (int rem : s) {
        vector<int> inf(n, 0); queue<int> q;
        for (int v : init) if (v != rem) { inf[v] = 1; q.push(v); }
        while (!q.empty()) { int u = q.front(); q.pop(); for (int w = 0; w < n; w++) if (g[u][w] && !inf[w]) { inf[w] = 1; q.push(w); } }
        int M = accumulate(inf.begin(), inf.end(), 0);
        if (M < bestM) { bestM = M; best = rem; }
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<vector<int>> g{{1,1,0},{1,1,0},{0,0,1}}; vector<int> in{0,1}; ok &= Solution().minMalwareSpread(g, in) == 0; }
    { vector<vector<int>> g{{1,0,0},{0,1,0},{0,0,1}}; vector<int> in{0,2}; ok &= Solution().minMalwareSpread(g, in) == 0; }
    { vector<vector<int>> g{{1,1,1},{1,1,1},{1,1,1}}; vector<int> in{1,2}; ok &= Solution().minMalwareSpread(g, in) == 1; }
    if (!ok) { cout << "FAIL 924 examples\n"; return 0; }
    mt19937 rng(107);
    for (int it = 0; it < 500; it++) {
        int n = 2 + rng() % 8; vector<vector<int>> g(n, vector<int>(n, 0));
        for (int i = 0; i < n; i++) { g[i][i] = 1; for (int j = i + 1; j < n; j++) if (rng() % 4 == 0) g[i][j] = g[j][i] = 1; }
        vector<int> perm(n); iota(perm.begin(), perm.end(), 0); shuffle(perm.begin(), perm.end(), rng);
        vector<int> in(perm.begin(), perm.begin() + 1 + rng() % n);
        if (Solution().minMalwareSpread(g, in) != brute(g, in)) { cout << "FAIL 924 brute\n"; return 0; }
    }
    cout << "OK 924\n";
}
