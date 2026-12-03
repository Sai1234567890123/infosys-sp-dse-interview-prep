// LC 1008 Construct Binary Search Tree from Preorder Traversal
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
    int idx = 0;
    // build the subtree whose values must all be < bound, consuming preorder from idx
    TreeNode* build(vector<int>& pre, int bound) {
        if (idx == (int)pre.size() || pre[idx] > bound) return nullptr;   // next value belongs higher up
        TreeNode* node = new TreeNode(pre[idx++]);
        node->left = build(pre, node->val);    // left subtree: values < node->val
        node->right = build(pre, bound);       // right subtree: values in (node->val, bound)
        return node;
    }
public:
    TreeNode* bstFromPreorder(vector<int>& preorder) {
        idx = 0;
        return build(preorder, INT_MAX);
    }
};
// ---- tests ----
string serialize(TreeNode* root) { // LeetCode level-order format
    vector<string> out; queue<TreeNode*> q; q.push(root);
    while (!q.empty()) {
        TreeNode* t = q.front(); q.pop();
        if (!t) { out.push_back("null"); continue; }
        out.push_back(to_string(t->val)); q.push(t->left); q.push(t->right);
    }
    while (!out.empty() && out.back() == "null") out.pop_back();
    string s = "[";
    for (size_t i = 0; i < out.size(); i++) s += (i ? "," : "") + out[i];
    return s + "]";
}
TreeNode* insertBST(TreeNode* r, int v) {
    if (!r) return new TreeNode(v);
    if (v < r->val) r->left = insertBST(r->left, v); else r->right = insertBST(r->right, v);
    return r;
}
void preorderOf(TreeNode* r, vector<int>& o) { if (!r) return; o.push_back(r->val); preorderOf(r->left, o); preorderOf(r->right, o); }
int main() {
    bool ok = true;
    vector<vector<int>> in = {{8,5,1,7,10,12},{1,3}}; vector<string> out = {"[8,5,10,1,7,null,12]","[1,null,3]"};
    for (int i = 0; i < 2; i++) { string got = serialize(Solution().bstFromPreorder(in[i])); if (got != out[i]) { ok = false; cout << "FAIL 1008 ex" << i + 1 << " got " << got << "\n"; } }
    mt19937 rng(7);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 12 + 1; vector<int> vals(50); iota(vals.begin(), vals.end(), 1); shuffle(vals.begin(), vals.end(), rng); vals.resize(n);
        TreeNode* r = nullptr; for (int v : vals) r = insertBST(r, v);       // random BST
        vector<int> pre; preorderOf(r, pre);
        if (serialize(Solution().bstFromPreorder(pre)) != serialize(r)) { ok = false; cout << "FAIL 1008 brute\n"; }
    }
    if (ok) cout << "OK 1008\n";
}
