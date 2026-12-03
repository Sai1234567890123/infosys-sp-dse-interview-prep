// LC 2246 Longest Path With Different Adjacent Characters
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int longestPath(vector<int>& parent, string s) {
        int n = parent.size();
        vector<vector<int>> ch(n);
        for (int i = 1; i < n; i++) ch[parent[i]].push_back(i);
        vector<int> order = {0};                     // BFS order: parents before children
        for (int i = 0; i < (int)order.size(); i++) for (int c : ch[order[i]]) order.push_back(c);
        vector<int> down(n, 1);                      // longest valid chain starting at v going down
        int best = 1;
        for (int i = n - 1; i >= 0; i--) {           // reverse BFS order = children are done first
            int v = order[i], top1 = 0, top2 = 0;    // two longest child chains that can attach to v
            for (int c : ch[v]) {
                if (s[c] == s[v]) continue;          // same letter: this edge cannot be used
                if (down[c] > top1) { top2 = top1; top1 = down[c]; }
                else if (down[c] > top2) top2 = down[c];
            }
            down[v] = 1 + top1;
            best = max(best, 1 + top1 + top2);       // path bending at v
        }
        return best;
    }
};
// ---- tests ----
int brute(const vector<int>& par, const string& s) {
    int n = par.size(), best = 1; vector<vector<int>> g(n);
    for (int i = 1; i < n; i++) { g[i].push_back(par[i]); g[par[i]].push_back(i); }
    for (int a = 0; a < n; a++) {
        vector<int> from(n, -2); from[a] = -1; queue<int> q; q.push(a);
        while (!q.empty()) { int u = q.front(); q.pop(); for (int v : g[u]) if (from[v] == -2) { from[v] = u; q.push(v); } }
        for (int b = 0; b < n; b++) { int len = 1; bool ok = true; for (int v = b; from[v] != -1; v = from[v]) { if (s[v] == s[from[v]]) ok = false; len++; } if (ok) best = max(best, len); }
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> p{-1,0,0,1,1,2}; ok &= Solution().longestPath(p, "abacbe") == 3; }
    { vector<int> p{-1,0,0,0}; ok &= Solution().longestPath(p, "aabc") == 3; }
    mt19937 rng(103);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 10;
        vector<int> perm(n); iota(perm.begin(), perm.end(), 0); shuffle(perm.begin() + 1, perm.end(), rng);  // relabel so parent may be > child
        vector<int> p(n, -1); for (int i = 1; i < n; i++) p[perm[i]] = perm[rng() % i];
        string s; for (int i = 0; i < n; i++) s += char('a' + rng() % 3);
        if (Solution().longestPath(p, s) != brute(p, s)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 2246" : "FAIL 2246") << "\n";
}
