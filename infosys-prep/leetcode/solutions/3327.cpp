// LC 3327 Check if DFS Strings Are Palindromes
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<bool> findAnswer(vector<int>& parent, string s) {
        int n = parent.size();
        vector<vector<int>> kids(n);
        for (int i = 1; i < n; i++) kids[parent[i]].push_back(i);   // pushed in increasing order
        // One post-order walk from the root builds the whole dfsStr. The string of dfs(x) is
        // the contiguous piece of it that ends at x's position and has length size[x].
        string post; post.reserve(n);
        vector<int> endPos(n), sz(n, 1);
        vector<pair<int,int>> st{{0, 0}};                            // (node, next child index)
        while (!st.empty()) {                                        // iterative: depth can be 1e5
            auto& [x, k] = st.back();
            if (k < (int)kids[x].size()) { int y = kids[x][k++]; st.push_back({y, 0}); continue; }
            endPos[x] = post.size();
            post += s[x];
            int done = x;
            st.pop_back();
            if (!st.empty()) sz[st.back().first] += sz[done];
        }
        // Manacher on "#a#b#...#": rad[c] = palindrome radius centred at c in the padded string
        string t = "#";
        for (char c : post) { t += c; t += '#'; }
        int m = t.size();
        vector<int> rad(m, 0);
        for (int c = 0, l = 0, r = -1; c < m; c++) {                 // [l, r] = rightmost palindrome
            int k = (c > r) ? 1 : min(rad[l + r - c], r - c + 1);
            while (c - k >= 0 && c + k < m && t[c - k] == t[c + k]) k++;
            rad[c] = k--;
            if (c + k > r) { l = c - k; r = c + k; }
        }
        vector<bool> ans(n);
        for (int x = 0; x < n; x++) {
            int L = endPos[x] - sz[x] + 1, R = endPos[x];             // piece post[L..R]
            int centre = L + R + 1;                                   // its centre in the padded string
            ans[x] = rad[centre] - 1 >= R - L + 1;                    // radius covers the whole piece
        }
        return ans;
    }
};
// ---- tests ----
vector<bool> brute(vector<int>& parent, string s) {
    int n = parent.size(); vector<vector<int>> kids(n); for (int i = 1; i < n; i++) kids[parent[i]].push_back(i);
    vector<bool> res;
    for (int i = 0; i < n; i++) {
        string str; function<void(int)> dfs = [&](int x) { for (int y : kids[x]) dfs(y); str += s[x]; };
        dfs(i); string rv(str.rbegin(), str.rend()); res.push_back(rv == str);
    }
    return res;
}
int main() {
    bool ok = true;
    { vector<int> p{-1,0,0,1,1,2}; ok &= Solution().findAnswer(p, "aababa") == vector<bool>({true,true,false,true,true,true}); }
    { vector<int> p{-1,0,0,0,0}; ok &= Solution().findAnswer(p, "aabcb") == vector<bool>({true,true,true,true,true}); }
    mt19937 rng(113);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 12; vector<int> p(n, -1);
        // random labels so children are not always added in sorted order
        vector<int> perm(n); iota(perm.begin(), perm.end(), 0); shuffle(perm.begin() + 1, perm.end(), rng);
        vector<int> par(n, -1); for (int v = 1; v < n; v++) par[perm[v]] = perm[rng() % v];
        string s; for (int i = 0; i < n; i++) s += 'a' + rng() % 2;
        if (Solution().findAnswer(par, s) != brute(par, s)) { ok = false; cout << "mismatch\n"; }
    }
    { int n = 100000; vector<int> p(n); p[0] = -1; for (int i = 1; i < n; i++) p[i] = i - 1; string s(n, 'a'); auto r = Solution().findAnswer(p, s); ok &= r[0] && r[n - 1]; }
    cout << (ok ? "OK 3327" : "FAIL 3327") << "\n";
}
