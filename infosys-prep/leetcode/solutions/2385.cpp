// LC 2385 Amount of Time for Binary Tree to Be Infected
#include <bits/stdc++.h>
using namespace std;
struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
};
class Solution {
public:
    int amountOfTime(TreeNode* root, int start) {
        unordered_map<TreeNode*, TreeNode*> parent;
        TreeNode* src = nullptr;
        vector<TreeNode*> st{root}; parent[root] = nullptr;
        while (!st.empty()) {                      // iterative: the tree can be 1e5 deep
            TreeNode* u = st.back(); st.pop_back();
            if (u->val == start) src = u;
            for (TreeNode* c : {u->left, u->right}) if (c) { parent[c] = u; st.push_back(c); }
        }
        // BFS by levels from the start node; the number of levels - 1 is the answer
        unordered_set<TreeNode*> seen{src};
        vector<TreeNode*> level{src};
        int minutes = -1;
        while (!level.empty()) {
            minutes++;
            vector<TreeNode*> next;
            for (TreeNode* u : level)
                for (TreeNode* v : {u->left, u->right, parent[u]})
                    if (v && !seen.count(v)) { seen.insert(v); next.push_back(v); }
            level = next;
        }
        return minutes;
    }
};
// ---- tests ----
const int NUL = INT_MIN;
TreeNode* build(const vector<int>& a) {
    if (a.empty() || a[0] == NUL) return nullptr;
    TreeNode* root = new TreeNode(a[0]); queue<TreeNode*> q; q.push(root); size_t i = 1;
    while (!q.empty() && i < a.size()) {
        TreeNode* u = q.front(); q.pop();
        if (i < a.size() && a[i] != NUL) { u->left = new TreeNode(a[i]); q.push(u->left); } i++;
        if (i < a.size() && a[i] != NUL) { u->right = new TreeNode(a[i]); q.push(u->right); } i++;
    }
    return root;
}
// random binary tree with values 0..n-1; also returns undirected distance matrix (Floyd)
vector<TreeNode*> randTree(int n, mt19937& rng, vector<vector<int>>& d) {
    vector<TreeNode*> nd; for (int i = 0; i < n; i++) nd.push_back(new TreeNode(i));
    d.assign(n, vector<int>(n, 1000)); for (int i = 0; i < n; i++) d[i][i] = 0;
    for (int v = 1; v < n; v++) {
        while (true) { int u = rng() % v; TreeNode*& slot = (rng() % 2) ? nd[u]->left : nd[u]->right;
            if (!slot) { slot = nd[v]; d[u][v] = d[v][u] = 1; break; } }
    }
    for (int k = 0; k < n; k++) for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
    return nd;
}
int main() {
    bool ok = true;
    ok &= Solution().amountOfTime(build({1,5,3,NUL,4,10,6,9,2}), 3) == 4;
    ok &= Solution().amountOfTime(build({1}), 1) == 0;
    { TreeNode* r = new TreeNode(1); TreeNode* c = r; for (int v = 2; v <= 100000; v++) { c->right = new TreeNode(v); c = c->right; }
      ok &= Solution().amountOfTime(r, 1) == 99999; ok &= Solution().amountOfTime(r, 50000) == 50000; }
    mt19937 rng(29);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 1 + rng() % 12; vector<vector<int>> d; auto nd = randTree(n, rng, d);
        int s = rng() % n, exp = *max_element(d[s].begin(), d[s].end());
        if (Solution().amountOfTime(nd[0], s) != exp) ok = false;
    }
    cout << (ok ? "OK 2385" : "FAIL 2385") << "\n";
}
