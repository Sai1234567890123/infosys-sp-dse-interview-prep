// LC 235 Lowest Common Ancestor of a Binary Search Tree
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
    TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q) {
        TreeNode* cur = root;
        while (cur) {
            if (p->val < cur->val && q->val < cur->val) cur = cur->left;        // both on the left
            else if (p->val > cur->val && q->val > cur->val) cur = cur->right;  // both on the right
            else return cur;   // they split here (or one of them is cur): this is the LCA
        }
        return nullptr;
    }
};
// ---- tests ----
const int NUL = INT_MIN;
TreeNode* build(vector<int> v) {
    if (v.empty() || v[0] == NUL) return nullptr;
    TreeNode* root = new TreeNode(v[0]); queue<TreeNode*> q; q.push(root); size_t i = 1;
    while (!q.empty() && i < v.size()) { TreeNode* u = q.front(); q.pop();
        if (i < v.size() && v[i] != NUL) { u->left = new TreeNode(v[i]); q.push(u->left); } i++;
        if (i < v.size() && v[i] != NUL) { u->right = new TreeNode(v[i]); q.push(u->right); } i++; }
    return root;
}
TreeNode* find(TreeNode* t, int x) { if (!t) return nullptr; if (t->val == x) return t; TreeNode* l = find(t->left, x); return l ? l : find(t->right, x); }
int main() {
    bool ok = true;
    auto chk = [&](vector<int> v, int p, int q, int exp) { TreeNode* r = build(v); TreeNode* a = Solution().lowestCommonAncestor(r, find(r, p), find(r, q)); if (!a || a->val != exp) { ok = false; puts("FAIL 235"); } };
    vector<int> t = {6,2,8,0,4,7,9,NUL,NUL,3,5};
    chk(t, 2, 8, 6); chk(t, 2, 4, 2); chk({2,1}, 2, 1, 2); chk(t, 3, 5, 4); chk(t, 0, 5, 2);
    if (ok) puts("OK 235");
}
