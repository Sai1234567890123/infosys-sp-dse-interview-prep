// LC 2049 Count Nodes With the Highest Score
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int countHighestScoreNodes(vector<int>& parents) {
        int n = parents.size();
        vector<vector<int>> kids(n);
        for (int i = 1; i < n; i++) kids[parents[i]].push_back(i);
        // BFS order from the root; reversed, it visits children before parents
        vector<int> order = {0};
        for (int i = 0; i < (int)order.size(); i++)
            for (int c : kids[order[i]]) order.push_back(c);
        vector<long long> sz(n, 1);
        for (int i = n - 1; i > 0; i--) sz[parents[order[i]]] += sz[order[i]];
        long long best = -1; int cnt = 0;
        for (int v = 0; v < n; v++) {
            long long score = 1;
            for (int c : kids[v]) score *= sz[c];   // each child subtree is one piece
            if (v != 0) score *= n - sz[v];          // the rest of the tree above v
            if (score > best) { best = score; cnt = 1; }
            else if (score == best) cnt++;
        }
        return cnt;   // score fits in long long: at most (n/3)^3 ~ 3.7e13
    }
};
// ---- tests ----
int brute(const vector<int>& par) {
    int n = par.size();
    vector<vector<int>> adj(n);
    for (int i = 1; i < n; i++) { adj[i].push_back(par[i]); adj[par[i]].push_back(i); }
    vector<long long> sc(n);
    for (int rem = 0; rem < n; rem++) {
        vector<int> seen(n, 0); seen[rem] = 1; long long prod = 1;
        for (int s = 0; s < n; s++) if (!seen[s]) {
            int c = 0; vector<int> st{s}; seen[s] = 1;
            while (!st.empty()) { int u = st.back(); st.pop_back(); c++; for (int w : adj[u]) if (!seen[w]) { seen[w] = 1; st.push_back(w); } }
            prod *= c;
        }
        sc[rem] = prod;
    }
    long long mx = *max_element(sc.begin(), sc.end());
    return count(sc.begin(), sc.end(), mx);
}
int main() {
    bool ok = true;
    { vector<int> p{-1,2,0,2,0}; ok &= Solution().countHighestScoreNodes(p) == 3; }
    { vector<int> p{-1,2,0}; ok &= Solution().countHighestScoreNodes(p) == 2; }
    mt19937 rng(7);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 2 + rng() % 10;
        vector<int> par(n, -1), ch(n, 0);
        for (int i = 1; i < n; i++) { int p; do p = rng() % i; while (ch[p] == 2); ch[p]++; par[i] = p; }
        vector<int> lab(n); iota(lab.begin(), lab.end(), 0); shuffle(lab.begin() + 1, lab.end(), rng);
        vector<int> P(n, -1); for (int i = 1; i < n; i++) P[lab[i]] = lab[par[i]];
        if (Solution().countHighestScoreNodes(P) != brute(P)) { ok = false; cout << "FAIL 2049 random n=" << n << "\n"; }
    }
    cout << (ok ? "OK 2049" : "FAIL 2049") << "\n";
}
