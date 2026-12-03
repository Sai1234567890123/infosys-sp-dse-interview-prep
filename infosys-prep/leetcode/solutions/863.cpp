// LC 863 All Nodes Distance K in Binary Tree
#include <bits/stdc++.h>
using namespace std;
struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode(int x) : val(x), left(NULL), right(NULL) {}
};
class Solution {
public:
    vector<int> distanceK(TreeNode* root, TreeNode* target, int k) {
        unordered_map<TreeNode*, TreeNode*> parent;     // lets us walk upward too
        vector<TreeNode*> st{root}; parent[root] = nullptr;
        while (!st.empty()) {
            TreeNode* u = st.back(); st.pop_back();
            for (TreeNode* c : {u->left, u->right}) if (c) { parent[c] = u; st.push_back(c); }
        }
        // BFS from target over the tree seen as an undirected graph
        unordered_set<TreeNode*> seen{target};
        vector<TreeNode*> level{target};
        for (int d = 0; d < k && !level.empty(); d++) {
            vector<TreeNode*> next;
            for (TreeNode* u : level)
                for (TreeNode* v : {u->left, u->right, parent[u]})
                    if (v && !seen.count(v)) { seen.insert(v); next.push_back(v); }
            level = next;
        }
        vector<int> ans;
        for (TreeNode* u : level) ans.push_back(u->val);
        return ans;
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
TreeNode* findNode(TreeNode* r, int v) { if (!r) return nullptr; if (r->val == v) return r; auto x = findNode(r->left, v); return x ? x : findNode(r->right, v); }
vector<int> sorted(vector<int> v) { sort(v.begin(), v.end()); return v; }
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
    { TreeNode* r = build({3,5,1,6,2,0,8,NUL,NUL,7,4}); ok &= sorted(Solution().distanceK(r, findNode(r, 5), 2)) == vector<int>{1,4,7}; }
    { TreeNode* r = build({1}); ok &= Solution().distanceK(r, findNode(r, 1), 3).empty(); }
    mt19937 rng(23);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 1 + rng() % 12; vector<vector<int>> d; auto nd = randTree(n, rng, d);
        int t = rng() % n, k = rng() % 6; vector<int> exp;
        for (int v = 0; v < n; v++) if (d[t][v] == k) exp.push_back(v);
        if (sorted(Solution().distanceK(nd[0], nd[t], k)) != exp) ok = false;
    }
    cout << (ok ? "OK 863" : "FAIL 863") << "\n";
}
