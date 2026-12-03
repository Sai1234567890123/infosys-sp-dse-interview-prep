// LC 1123 Lowest Common Ancestor of Deepest Leaves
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
    // returns {height of subtree, LCA of the deepest leaves inside it}
    pair<int, TreeNode*> dfs(TreeNode* node) {
        if (!node) return {0, nullptr};
        auto L = dfs(node->left), R = dfs(node->right);
        if (L.first > R.first) return {L.first + 1, L.second};   // all deepest leaves are on the left
        if (R.first > L.first) return {R.first + 1, R.second};   // all deepest leaves are on the right
        return {L.first + 1, node};                              // equal depth on both sides: node is the LCA
    }
public:
    TreeNode* lcaDeepestLeaves(TreeNode* root) {
        return dfs(root).second;
    }
};
// ---- tests ----
const int NUL = INT_MIN;
TreeNode* build(const vector<int>& a) {              // LeetCode level-order format
    if (a.empty() || a[0] == NUL) return nullptr;
    TreeNode* root = new TreeNode(a[0]); queue<TreeNode*> q; q.push(root); size_t i = 1;
    while (!q.empty() && i < a.size()) {
        TreeNode* t = q.front(); q.pop();
        if (i < a.size() && a[i] != NUL) { t->left = new TreeNode(a[i]); q.push(t->left); } i++;
        if (i < a.size() && a[i] != NUL) { t->right = new TreeNode(a[i]); q.push(t->right); } i++;
    }
    return root;
}
string ser(TreeNode* t) { return t ? "(" + to_string(t->val) + ser(t->left) + ser(t->right) + ")" : "#"; }
int depth(TreeNode* t) { return t ? 1 + max(depth(t->left), depth(t->right)) : 0; }
bool path(TreeNode* t, TreeNode* x, vector<TreeNode*>& p) {
    if (!t) return false;
    p.push_back(t);
    if (t == x || path(t->left, x, p) || path(t->right, x, p)) return true;
    p.pop_back(); return false;
}
TreeNode* brute(TreeNode* root) {                  // collect deepest nodes, intersect their root paths
    int D = depth(root); vector<TreeNode*> deep;
    function<void(TreeNode*, int)> go = [&](TreeNode* t, int d) { if (!t) return; if (d == D) deep.push_back(t); go(t->left, d + 1); go(t->right, d + 1); };
    go(root, 1);
    vector<TreeNode*> common; path(root, deep[0], common);
    for (auto x : deep) { vector<TreeNode*> p; path(root, x, p); size_t k = 0; while (k < p.size() && k < common.size() && p[k] == common[k]) k++; common.resize(k); }
    return common.back();
}
int main() {
    bool ok = true;
    { auto r = build({3,5,1,6,2,0,8,NUL,NUL,7,4}); ok &= ser(Solution().lcaDeepestLeaves(r)) == ser(build({2,7,4})); }
    { auto r = build({1}); ok &= ser(Solution().lcaDeepestLeaves(r)) == ser(build({1})); }
    { auto r = build({0,1,3,NUL,2}); ok &= ser(Solution().lcaDeepestLeaves(r)) == ser(build({2})); }
    if (!ok) cout << "FAIL 1123 example\n";
    mt19937 rng(43);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 12; vector<TreeNode*> nodes{new TreeNode(0)};
        for (int v = 1; v < n; v++) {                 // attach to a random free child slot
            while (true) { TreeNode* p = nodes[rng() % nodes.size()]; TreeNode*& slot = rng() % 2 ? p->left : p->right;
                if (!slot) { slot = new TreeNode(v); nodes.push_back(slot); break; } }
        }
        if (Solution().lcaDeepestLeaves(nodes[0]) != brute(nodes[0])) { ok = false; cout << "FAIL 1123 brute\n"; }
    }
    if (ok) cout << "OK 1123\n";
}
