// LC 450 Delete Node in a BST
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
    TreeNode* deleteNode(TreeNode* root, int key) {
        if (!root) return nullptr;                       // key not found
        if (key < root->val) { root->left = deleteNode(root->left, key); return root; }
        if (key > root->val) { root->right = deleteNode(root->right, key); return root; }
        // root is the node to delete
        if (!root->left) return root->right;            // 0 or 1 child: lift the other side up
        if (!root->right) return root->left;
        // 2 children: copy in the in-order successor (smallest of the right subtree), then delete it there
        TreeNode* succ = root->right;
        while (succ->left) succ = succ->left;
        root->val = succ->val;
        root->right = deleteNode(root->right, succ->val);
        return root;
    }
};
// ---- tests ----
TreeNode* build(const vector<optional<int>>& v) {   // LeetCode level-order format
    if (v.empty() || !v[0]) return nullptr;
    TreeNode* root = new TreeNode(*v[0]); queue<TreeNode*> q; q.push(root); size_t i = 1;
    while (!q.empty() && i < v.size()) {
        TreeNode* t = q.front(); q.pop();
        if (i < v.size() && v[i]) { t->left = new TreeNode(*v[i]); q.push(t->left); } i++;
        if (i < v.size() && v[i]) { t->right = new TreeNode(*v[i]); q.push(t->right); } i++;
    }
    return root;
}
bool isBST(TreeNode* t, long long lo, long long hi, vector<int>& vals) {
    if (!t) return true;
    if (t->val <= lo || t->val >= hi) return false;
    bool a = isBST(t->left, lo, t->val, vals); vals.push_back(t->val); return a && isBST(t->right, t->val, hi, vals);
}
int height(TreeNode* t) { return t ? 1 + max(height(t->left), height(t->right)) : 0; }
bool check(TreeNode* res, set<int> want) {   // valid BST holding exactly the expected values
    vector<int> v; if (!isBST(res, LLONG_MIN, LLONG_MAX, v)) return false;
    return set<int>(v.begin(), v.end()) == want && v.size() == want.size();
}
TreeNode* insertBST(TreeNode* t, int x) { if (!t) return new TreeNode(x); if (x < t->val) t->left = insertBST(t->left, x); else t->right = insertBST(t->right, x); return t; }
int main() {
    bool ok = true;
    { auto r = Solution().deleteNode(build({5,3,6,2,4,nullopt,7}), 3); ok &= check(r, {5,4,6,2,7}) && height(r) <= 3; }
    { auto r = Solution().deleteNode(build({5,3,6,2,4,nullopt,7}), 0); ok &= check(r, {5,3,6,2,4,7}); }
    { auto r = Solution().deleteNode(build({}), 0); ok &= r == nullptr; }
    mt19937 rng(103);
    for (int it = 0; it < 400 && ok; it++) {
        int n = rng() % 12; set<int> s; TreeNode* root = nullptr;
        for (int i = 0; i < n; i++) { int x = (int)(rng() % 30) - 15; if (s.insert(x).second) root = insertBST(root, x); }
        int key = (int)(rng() % 34) - 17; int h0 = height(root);
        auto r = Solution().deleteNode(root, key); s.erase(key);
        if (!check(r, s) || height(r) > h0) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 450" : "FAIL 450") << "\n";
}
