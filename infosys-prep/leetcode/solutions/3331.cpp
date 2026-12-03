// LC 3331 Find Subtree Sizes After Changes
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> findSubtreeSizes(vector<int>& parent, string s) {
        int n = parent.size();
        vector<vector<int>> kids(n);
        for (int i = 1; i < n; i++) kids[parent[i]].push_back(i);
        vector<int> newPar(parent), saved(n), order;
        int last[26]; fill(last, last + 26, -1);     // last[c] = deepest ancestor (on current DFS path) with letter c
        vector<pair<int,bool>> st{{0, false}};       // iterative DFS: (node, leaving?)
        while (!st.empty()) {
            auto [u, leaving] = st.back(); st.pop_back();
            int c = s[u] - 'a';
            if (leaving) { last[c] = saved[u]; continue; }       // restore when leaving u's subtree
            order.push_back(u);
            if (u != 0 && last[c] != -1) newPar[u] = last[c];  // closest ancestor with the same letter
            saved[u] = last[c]; last[c] = u;
            st.push_back({u, true});
            for (int v : kids[u]) st.push_back({v, false});
        }
        // a new parent is always an old ancestor, so reverse preorder handles children before parents
        vector<int> sz(n, 1);
        for (int i = n - 1; i > 0; i--) { int u = order[i]; sz[newPar[u]] += sz[u]; }
        return sz;
    }
};
// ---- tests ----
vector<int> brute(const vector<int>& par, const string& s) {
    int n = par.size(); vector<int> np(par);
    for (int x = 1; x < n; x++) for (int y = par[x]; y != -1; y = par[y]) if (s[y] == s[x]) { np[x] = y; break; }
    vector<int> sz(n, 0);
    for (int x = 0; x < n; x++) for (int y = x; y != -1; y = np[y]) sz[y]++;
    return sz;
}
int main() {
    bool ok = true;
    { vector<int> p{-1,0,0,1,1,1}; ok &= Solution().findSubtreeSizes(p, "abaabc") == vector<int>({6,3,1,1,1,1}); }
    { vector<int> p{-1,0,4,0,1}; ok &= Solution().findSubtreeSizes(p, "abbba") == vector<int>({5,2,1,1,1}); }
    if (!ok) { cout << "FAIL 3331 examples\n"; return 0; }
    mt19937 rng(131);
    for (int it = 0; it < 400; it++) {
        int n = 1 + rng() % 12; vector<int> perm(n); iota(perm.begin(), perm.end(), 0); shuffle(perm.begin() + 1, perm.end(), rng);
        vector<int> p(n, -1); for (int i = 1; i < n; i++) p[perm[i]] = perm[rng() % i];
        string s(n, 'a'); for (auto& c : s) c = 'a' + rng() % 3;
        if (Solution().findSubtreeSizes(p, s) != brute(p, s)) { cout << "FAIL 3331 brute\n"; return 0; }
    }
    { int n = 100000; vector<int> p(n); p[0] = -1; for (int i = 1; i < n; i++) p[i] = i - 1; string s(n, 'a');   // deep path
      auto r = Solution().findSubtreeSizes(p, s); ok &= r[0] == n && r[n-1] == 1; }
    cout << (ok ? "OK 3331\n" : "FAIL 3331 deep\n");
}
