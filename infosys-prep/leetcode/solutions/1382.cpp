// LC 1382 Balance a Binary Search Tree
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
    vector<TreeNode*> order;                       // nodes in sorted (inorder) order
    void inorder(TreeNode* t) {
        if (!t) return;
        inorder(t->left); order.push_back(t); inorder(t->right);
    }
    TreeNode* build(int lo, int hi) {              // balanced tree from order[lo..hi]
        if (lo > hi) return nullptr;
        int mid = (lo + hi) / 2;                   // middle element as root splits sizes evenly
        TreeNode* root = order[mid];
        root->left = build(lo, mid - 1);
        root->right = build(mid + 1, hi);
        return root;
    }
public:
    TreeNode* balanceBST(TreeNode* root) {
        order.clear();
        inorder(root);
        return build(0, (int)order.size() - 1);
    }
};
// ---- tests ----
int height(TreeNode* t, bool& balanced) {
    if (!t) return 0;
    int l = height(t->left, balanced), r = height(t->right, balanced);
    if (abs(l - r) > 1) balanced = false;
    return 1 + max(l, r);
}
void vals(TreeNode* t, vector<int>& v) { if (!t) return; vals(t->left, v); v.push_back(t->val); vals(t->right, v); }
TreeNode* insertBST(TreeNode* t, int x) { if (!t) return new TreeNode(x); if (x < t->val) t->left = insertBST(t->left, x); else t->right = insertBST(t->right, x); return t; }
bool valid(TreeNode* out, vector<int> expectSorted) {   // any balanced BST with the same values is accepted
    bool bal = true; height(out, bal);
    vector<int> v; vals(out, v);
    return bal && v == expectSorted;                    // inorder sorted & equal values => same-value BST
}
int main() {
    bool ok = true;
    { TreeNode* r = nullptr; for (int x : {1,2,3,4}) r = insertBST(r, x); ok &= valid(Solution().balanceBST(r), {1,2,3,4}); }
    { TreeNode* r = nullptr; for (int x : {2,1,3}) r = insertBST(r, x); ok &= valid(Solution().balanceBST(r), {1,2,3}); }
    mt19937 rng(157);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 40; set<int> st; while ((int)st.size() < n) st.insert(1 + rng() % 100000);
        vector<int> v(st.begin(), st.end()); if (it % 3) shuffle(v.begin(), v.end(), rng);   // 1/3 sorted (chains)
        TreeNode* r = nullptr; for (int x : v) r = insertBST(r, x);
        if (!valid(Solution().balanceBST(r), vector<int>(st.begin(), st.end()))) { ok = false; cout << "FAIL 1382\n"; }
    }
    cout << (ok ? "OK 1382" : "FAIL 1382") << "\n";
}
