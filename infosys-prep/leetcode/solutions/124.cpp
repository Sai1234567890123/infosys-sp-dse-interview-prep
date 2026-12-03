// LC 124 Binary Tree Maximum Path Sum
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
    int best;
    // returns the best sum of a downward path starting at node
    int gain(TreeNode* node) {
        if (!node) return 0;
        int l = max(0, gain(node->left));     // drop a negative branch
        int r = max(0, gain(node->right));
        best = max(best, node->val + l + r);  // path that bends at this node
        return node->val + max(l, r);         // parent can extend only one side
    }
public:
    int maxPathSum(TreeNode* root) {
        best = INT_MIN;
        gain(root);
        return best;
    }
};
// ---- tests ----
const int NUL = INT_MIN;
TreeNode* build(vector<int> v) {
    if (v.empty() || v[0] == NUL) return nullptr;
    TreeNode* root = new TreeNode(v[0]); queue<TreeNode*> q; q.push(root); size_t i = 1;
    while (!q.empty() && i < v.size()) {
        TreeNode* c = q.front(); q.pop();
        if (i < v.size() && v[i] != NUL) { c->left = new TreeNode(v[i]); q.push(c->left); } i++;
        if (i < v.size() && v[i] != NUL) { c->right = new TreeNode(v[i]); q.push(c->right); } i++;
    }
    return root;
}
int brute(TreeNode* root) {   // every pair of nodes: sum along the tree path (BFS on undirected tree)
    vector<TreeNode*> nodes; map<TreeNode*, vector<TreeNode*>> adj; vector<TreeNode*> st = {root};
    while (!st.empty()) { auto u = st.back(); st.pop_back(); nodes.push_back(u);
        for (auto c : {u->left, u->right}) if (c) { adj[u].push_back(c); adj[c].push_back(u); st.push_back(c); } }
    int best = INT_MIN;
    for (auto s : nodes) {
        map<TreeNode*, int> d; d[s] = s->val; queue<TreeNode*> q; q.push(s);
        while (!q.empty()) { auto u = q.front(); q.pop(); best = max(best, d[u]);
            for (auto v : adj[u]) if (!d.count(v)) { d[v] = d[u] + v->val; q.push(v); } }
    }
    return best;
}
int main() {
    Solution sol; bool ok = true;
    ok &= sol.maxPathSum(build({1,2,3})) == 6;
    ok &= sol.maxPathSum(build({-10,9,20,NUL,NUL,15,7})) == 42;
    ok &= sol.maxPathSum(build({-3})) == -3;
    mt19937 rng(124);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 12 + 1; vector<int> v(n); for (auto& x : v) x = rng() % 4 == 0 ? NUL : (int)(rng() % 21) - 10;
        v[0] = (int)(rng() % 21) - 10;
        TreeNode* r = build(v);
        if (sol.maxPathSum(r) != brute(r)) ok = false;
    }
    puts(ok ? "OK 124" : "FAIL 124");
}
