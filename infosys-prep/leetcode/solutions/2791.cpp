// LC 2791 Count Paths That Can Form a Palindrome in a Tree
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long countPalindromePaths(vector<int>& parent, string s) {
        int n = parent.size();
        vector<vector<int>> ch(n);
        for (int i = 1; i < n; i++) ch[parent[i]].push_back(i);
        // mask[v] = parity of each letter on the root -> v path (bit c set = odd count of letter c)
        vector<int> mask(n, 0), order = {0};
        for (size_t k = 0; k < order.size(); k++)                 // BFS order from the root
            for (int c : ch[order[k]]) { mask[c] = mask[order[k]] ^ (1 << (s[c] - 'a')); order.push_back(c); }
        // path(u, v) parity = mask[u] ^ mask[v] (the shared part above the LCA cancels out).
        // A rearrangeable palindrome needs at most one odd letter: XOR is 0 or a single bit.
        unordered_map<int, int> cnt;
        cnt.reserve(2 * n);
        long long ans = 0;
        for (int v : order) {
            int m = mask[v];
            auto it = cnt.find(m); if (it != cnt.end()) ans += it->second;            // XOR == 0
            for (int b = 0; b < 26; b++) {                                            // XOR == one bit
                auto jt = cnt.find(m ^ (1 << b)); if (jt != cnt.end()) ans += jt->second;
            }
            cnt[m]++;
        }
        return ans;
    }
};
// ---- tests ----
long long brute(vector<int>& par, string s) {
    int n = par.size(); vector<int> depth(n, -1);
    function<int(int)> dep = [&](int v) { if (v == 0) return depth[v] = 0; if (depth[v] >= 0) return depth[v]; return depth[v] = dep(par[v]) + 1; };
    for (int v = 0; v < n; v++) dep(v);
    long long c = 0;
    for (int u = 0; u < n; u++) for (int v = u + 1; v < n; v++) {
        int a = u, b = v, cnt[26] = {0};
        while (a != b) { if (depth[a] < depth[b]) swap(a, b); cnt[s[a] - 'a']++; a = par[a]; }
        int odd = 0; for (int x : cnt) odd += x % 2; if (odd <= 1) c++;
    }
    return c;
}
int main() {
    bool ok = true;
    { vector<int> p = {-1,0,0,1,1,2}; if (Solution().countPalindromePaths(p, "acaabc") != 8) { ok = false; cout << "FAIL 2791 ex1\n"; } }
    { vector<int> p = {-1,0,0,0,0}; if (Solution().countPalindromePaths(p, "aaaaa") != 10) { ok = false; cout << "FAIL 2791 ex2\n"; } }
    mt19937 rng(18);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 12 + 1; vector<int> perm(n); iota(perm.begin(), perm.end(), 0); shuffle(perm.begin() + 1, perm.end(), rng);
        vector<int> p(n, -1); for (int i = 1; i < n; i++) p[perm[i]] = perm[rng() % i];   // parents with any index
        string s; for (int i = 0; i < n; i++) s += char('a' + rng() % 3);
        if (Solution().countPalindromePaths(p, s) != brute(p, s)) { ok = false; cout << "FAIL 2791 brute\n"; }
    }
    if (ok) cout << "OK 2791\n";
}
