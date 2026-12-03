// LC 3615 Longest Palindromic Path in Graph
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxLen(int n, vector<vector<int>>& edges, string label) {
        vector<vector<int>> adj(n);
        for (auto& e : edges) { adj[e[0]].push_back(e[1]); adj[e[1]].push_back(e[0]); }
        // Grow a palindrome from its centre outwards: state = (visited mask, end u, end v), u <= v.
        // Both ends step to fresh neighbours carrying the SAME label, so the path stays a palindrome.
        vector<vector<char>> seen(1 << n, vector<char>(n * n, 0));
        vector<tuple<int,int,int>> st;
        auto push = [&](int mask, int u, int v) {
            if (u > v) swap(u, v);
            if (!seen[mask][u * n + v]) { seen[mask][u * n + v] = 1; st.push_back({mask, u, v}); }
        };
        for (int i = 0; i < n; i++) push(1 << i, i, i);                          // odd length centre
        for (auto& e : edges) if (label[e[0]] == label[e[1]]) push((1 << e[0]) | (1 << e[1]), e[0], e[1]);   // even centre
        int best = 0;
        while (!st.empty() && best < n) {
            auto [mask, u, v] = st.back(); st.pop_back();
            best = max(best, __builtin_popcount(mask));
            for (int a : adj[u]) if (!(mask >> a & 1))
                for (int b : adj[v]) if (b != a && !(mask >> b & 1) && label[a] == label[b])
                    push(mask | 1 << a | 1 << b, a, b);
        }
        return best;
    }
};
// ---- tests ----
int bruteBest;
void dfs(int u, int mask, string& cur, vector<vector<int>>& adj, string& lab) {
    string r = cur; reverse(r.begin(), r.end()); if (r == cur) bruteBest = max(bruteBest, (int)cur.size());
    for (int v : adj[u]) if (!(mask >> v & 1)) { cur += lab[v]; dfs(v, mask | 1 << v, cur, adj, lab); cur.pop_back(); }
}
int main() {
    bool ok = true;
    { vector<vector<int>> e = {{0,1},{1,2}}; if (Solution().maxLen(3, e, "aba") != 3) { ok = false; cout << "FAIL 3615 ex1\n"; } }
    { vector<vector<int>> e = {{0,1},{0,2}}; if (Solution().maxLen(3, e, "abc") != 1) { ok = false; cout << "FAIL 3615 ex2\n"; } }
    { vector<vector<int>> e = {{0,2},{0,3},{3,1}}; if (Solution().maxLen(4, e, "bbac") != 3) { ok = false; cout << "FAIL 3615 ex3\n"; } }
    mt19937 rng(17);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 8 + 1; vector<vector<int>> e; set<pair<int,int>> es;
        for (int i = 1; i < n; i++) { int p = rng() % i; e.push_back({p, i}); es.insert({p, i}); }
        for (int k = 0; k < n; k++) { int a = rng() % n, b = rng() % n; if (a > b) swap(a, b); if (a != b && !es.count({a, b})) { es.insert({a, b}); e.push_back({a, b}); } }
        string lab; for (int i = 0; i < n; i++) lab += char('a' + rng() % 3);
        vector<vector<int>> adj(n); for (auto& x : e) { adj[x[0]].push_back(x[1]); adj[x[1]].push_back(x[0]); }
        bruteBest = 0; for (int s = 0; s < n; s++) { string c(1, lab[s]); dfs(s, 1 << s, c, adj, lab); }
        if (Solution().maxLen(n, e, lab) != bruteBest) { ok = false; cout << "FAIL 3615 brute\n"; }
    }
    // timing: dense graphs with few labels
    for (string lab : {string("aaaaaaabbbbbbc"), string("abcdefgabcdefg"), string("aabbccddeeffgh")}) {
        vector<vector<int>> e; for (int i = 0; i < 14; i++) for (int j = i + 1; j < 14; j++) e.push_back({i, j});
        auto t0 = clock(); Solution().maxLen(14, e, lab);
        if ((double)(clock() - t0) / CLOCKS_PER_SEC > 1.0) { ok = false; cout << "FAIL 3615 too slow\n"; }
    }
    if (ok) cout << "OK 3615\n";
}
