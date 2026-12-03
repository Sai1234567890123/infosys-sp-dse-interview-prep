// LC 114 Flatten Binary Tree to Linked List
#include <bits/stdc++.h>
using namespace std;
// Definition for a binary tree node (as on LeetCode).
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
    void flatten(TreeNode* root) {
        // In preorder, the right subtree comes right after the LAST node of the left subtree
        // (its rightmost node). So hang the right subtree there, then move the left subtree to the right.
        for (TreeNode* cur = root; cur; cur = cur->right) {
            if (!cur->left) continue;
            TreeNode* pre = cur->left;
            while (pre->right) pre = pre->right;    // rightmost node of the left subtree
            pre->right = cur->right;
            cur->right = cur->left;
            cur->left = nullptr;
        }
    }
};
// ---- tests ----
const int NUL = INT_MIN;
TreeNode* build(const vector<int>& a) {               // LeetCode level-order format
    if (a.empty() || a[0] == NUL) return nullptr;
    TreeNode* root = new TreeNode(a[0]); queue<TreeNode*> q; q.push(root); size_t i = 1;
    while (!q.empty() && i < a.size()) {
        TreeNode* t = q.front(); q.pop();
        if (i < a.size() && a[i] != NUL) { t->left = new TreeNode(a[i]); q.push(t->left); } i++;
        if (i < a.size() && a[i] != NUL) { t->right = new TreeNode(a[i]); q.push(t->right); } i++;
    }
    return root;
}
void preorder(TreeNode* t, vector<int>& out) { if (!t) return; out.push_back(t->val); preorder(t->left, out); preorder(t->right, out); }
bool verify(TreeNode* root, const vector<int>& exp) {
    vector<int> got;
    for (TreeNode* c = root; c; c = c->right) { if (c->left) return false; got.push_back(c->val); }
    return got == exp;
}
mt19937 rng(114);
TreeNode* gen(int& budget) {
    if (budget == 0 || rng() % 4 == 0) return nullptr;
    budget--; TreeNode* t = new TreeNode((int)(rng() % 201) - 100);
    t->left = gen(budget); t->right = gen(budget); return t;
}
int main() {
    bool ok = true;
    { TreeNode* r = build({1,2,5,3,4,NUL,6}); Solution().flatten(r); if (!verify(r, {1,2,3,4,5,6})) { ok = false; cout << "ex1 failed\n"; } }
    { TreeNode* r = build({}); Solution().flatten(r); if (!verify(r, {})) { ok = false; cout << "ex2 failed\n"; } }
    { TreeNode* r = build({0}); Solution().flatten(r); if (!verify(r, {0})) { ok = false; cout << "ex3 failed\n"; } }
    for (int it = 0; it < 500 && ok; it++) {
        int budget = 1 + rng() % 20; TreeNode* r = gen(budget);
        vector<int> pre; preorder(r, pre); Solution().flatten(r);
        if (!verify(r, pre)) { ok = false; cout << "brute failed\n"; }
    }
    cout << (ok ? "OK 114" : "FAIL 114") << "\n";
}
