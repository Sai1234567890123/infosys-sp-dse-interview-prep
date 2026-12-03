// LC 839 Similar String Groups
#include <bits/stdc++.h>
using namespace std;
class Solution {
    vector<int> parent;
    int find(int x) { while (parent[x] != x) x = parent[x] = parent[parent[x]]; return x; }
    // all words are anagrams, so "similar" means they differ in exactly 0 or 2 positions
    bool similar(const string& a, const string& b) {
        int diff = 0;
        for (size_t i = 0; i < a.size(); i++)
            if (a[i] != b[i] && ++diff > 2) return false;
        return diff == 0 || diff == 2;
    }
public:
    int numSimilarGroups(vector<string>& strs) {
        int n = strs.size(), groups = n;
        parent.resize(n);
        iota(parent.begin(), parent.end(), 0);
        for (int i = 0; i < n; i++)
            for (int j = i + 1; j < n; j++) {
                int a = find(i), b = find(j);
                if (a != b && similar(strs[i], strs[j])) { parent[a] = b; groups--; }   // merge two groups
            }
        return groups;
    }
};
// ---- tests ----
int brute(vector<string> s) {   // similarity by trying every swap, groups by DFS
    int n = s.size(); vector<vector<int>> adj(n);
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) if (i != j) {
        bool sim = s[i] == s[j];
        for (size_t a = 0; a < s[i].size() && !sim; a++) for (size_t b = a + 1; b < s[i].size() && !sim; b++) { string t = s[i]; swap(t[a], t[b]); if (t == s[j]) sim = true; }
        if (sim) adj[i].push_back(j);
    }
    vector<int> vis(n, 0); int g = 0;
    for (int i = 0; i < n; i++) if (!vis[i]) { g++; vector<int> st{i}; vis[i] = 1; while (!st.empty()) { int u = st.back(); st.pop_back(); for (int v : adj[u]) if (!vis[v]) { vis[v] = 1; st.push_back(v); } } }
    return g;
}
int main() {
    bool ok = true;
    { vector<string> s{"tars","rats","arts","star"}; ok &= Solution().numSimilarGroups(s) == 2; }
    { vector<string> s{"omv","ovm"}; ok &= Solution().numSimilarGroups(s) == 1; }
    mt19937 rng(36);
    for (int it = 0; it < 400 && ok; it++) {
        int L = 1 + rng() % 5; string base(L, 'a'); for (auto& c : base) c = 'a' + rng() % 3;
        int n = 1 + rng() % 8; vector<string> s;
        for (int i = 0; i < n; i++) { string t = base; shuffle(t.begin(), t.end(), rng); s.push_back(t); }
        if (Solution().numSimilarGroups(s) != brute(s)) ok = false;
    }
    cout << (ok ? "OK 839" : "FAIL 839") << "\n";
}
