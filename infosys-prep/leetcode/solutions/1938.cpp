// LC 1938 Maximum Genetic Difference Query
#include <bits/stdc++.h>
using namespace std;
class Solution {
    static const int B = 18;                       // values < 2^18 (vali <= 2*10^5)
    vector<array<int, 2>> ch;                      // binary trie children
    vector<int> cnt;                               // how many stored numbers pass through a trie node
    void update(int x, int d) {                    // d = +1 insert, -1 erase
        int u = 0;
        for (int b = B - 1; b >= 0; b--) {
            int bit = x >> b & 1;
            if (!ch[u][bit]) { ch[u][bit] = ch.size(); ch.push_back({0, 0}); cnt.push_back(0); }
            u = ch[u][bit];
            cnt[u] += d;
        }
    }
    int query(int x) {                             // max x XOR (stored value)
        int u = 0, res = 0;
        for (int b = B - 1; b >= 0; b--) {
            int want = (x >> b & 1) ^ 1;           // prefer the opposite bit
            int v = ch[u][want];
            if (v && cnt[v] > 0) { res |= 1 << b; u = v; }
            else u = ch[u][want ^ 1];
        }
        return res;
    }
public:
    vector<int> maxGeneticDifference(vector<int>& parents, vector<vector<int>>& queries) {
        int n = parents.size(), root = 0;
        vector<vector<int>> kids(n), qs(n);
        for (int i = 0; i < n; i++) {
            if (parents[i] == -1) root = i; else kids[parents[i]].push_back(i);
        }
        for (int i = 0; i < (int)queries.size(); i++) qs[queries[i][0]].push_back(i);
        ch.assign(1, {0, 0}); cnt.assign(1, 0);
        vector<int> ans(queries.size());
        // iterative DFS: the trie always holds exactly the nodes on the root -> current path
        vector<pair<int, int>> st{{root, 0}};
        update(root, 1);
        while (!st.empty()) {
            int u = st.back().first;
            int idx = st.back().second++;          // index of the next child to visit
            if (idx == 0)                          // first time at u: answer its queries
                for (int q : qs[u]) ans[q] = query(queries[q][1]);
            if (idx < (int)kids[u].size()) {
                int v = kids[u][idx];
                update(v, 1);
                st.push_back({v, 0});
            } else {
                update(u, -1);                     // leaving u: remove it from the path
                st.pop_back();
            }
        }
        return ans;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<int> p{-1,0,1,1}; vector<vector<int>> q{{0,2},{3,2},{2,5}}; if (Solution().maxGeneticDifference(p, q) != vector<int>{2,3,7}) ok = false; }
    { vector<int> p{3,7,-1,2,0,7,0,2}; vector<vector<int>> q{{4,6},{1,15},{0,5}}; if (Solution().maxGeneticDifference(p, q) != vector<int>{6,14,7}) ok = false; }
    mt19937 rng(19);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 2 + rng() % 30;
        vector<int> perm(n); iota(perm.begin(), perm.end(), 0); shuffle(perm.begin(), perm.end(), rng);
        vector<int> p(n); p[perm[0]] = -1;
        for (int i = 1; i < n; i++) p[perm[i]] = perm[rng() % i];
        int qn = 1 + rng() % 10; vector<vector<int>> q(qn);
        for (auto &x : q) x = {(int)(rng() % n), (int)(rng() % 200001)};
        auto r = Solution().maxGeneticDifference(p, q);
        for (int i = 0; i < qn; i++) {
            int best = 0; for (int u = q[i][0]; u != -1; u = p[u]) best = max(best, u ^ q[i][1]);
            if (best != r[i]) ok = false;
        }
    }
    cout << (ok ? "OK 1938" : "FAIL 1938") << "\n";
}
