// LC 1373 Maximum Sum BST in Binary Tree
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
    struct Info { bool bst; int mn, mx, sum; };
    int best = 0;                             // empty BST has sum 0
    Info dfs(TreeNode* node) {
        if (!node) return {true, INT_MAX, INT_MIN, 0}; // empty: fits under any parent
        Info L = dfs(node->left), R = dfs(node->right); // post-order: children first
        if (L.bst && R.bst && L.mx < node->val && node->val < R.mn) {
            int s = L.sum + R.sum + node->val;
            best = max(best, s);
            return {true, min(L.mn, node->val), max(R.mx, node->val), s};
        }
        return {false, 0, 0, 0};              // not a BST: no ancestor can be one either
    }
    int maxSumBST(TreeNode* root) {
        best = 0;
        dfs(root);
        return best;
    }
};
// ---- tests ----
const int NUL = INT_MIN;
TreeNode* build(const vector<int>& a) {
    if (a.empty() || a[0] == NUL) return nullptr;
    TreeNode* r = new TreeNode(a[0]); queue<TreeNode*> q; q.push(r); size_t i = 1;
    while (!q.empty() && i < a.size()) { TreeNode* c = q.front(); q.pop();
        if (i < a.size() && a[i] != NUL) { c->left = new TreeNode(a[i]); q.push(c->left); } i++;
        if (i < a.size() && a[i] != NUL) { c->right = new TreeNode(a[i]); q.push(c->right); } i++; }
    return r;
}
void inorder(TreeNode* t, vector<int>& v) { if (!t) return; inorder(t->left, v); v.push_back(t->val); inorder(t->right, v); }
int bruteAll(TreeNode* t) { // check every subtree via its inorder sequence
    if (!t) return 0;
    vector<int> v; inorder(t, v); bool inc = true; for (size_t i = 1; i < v.size(); i++) if (v[i] <= v[i - 1]) inc = false;
    int here = inc ? accumulate(v.begin(), v.end(), 0) : 0;
    return max({0, here, bruteAll(t->left), bruteAll(t->right)});
}
int main() {
    bool ok = true;
    if (Solution().maxSumBST(build({1,4,3,2,4,2,5,NUL,NUL,NUL,NUL,NUL,NUL,4,6})) != 20) { ok = false; cout << "FAIL 1373 ex1\n"; }
    if (Solution().maxSumBST(build({4,3,NUL,1,2})) != 2) { ok = false; cout << "FAIL 1373 ex2\n"; }
    if (Solution().maxSumBST(build({-4,-2,-5})) != 0) { ok = false; cout << "FAIL 1373 ex3\n"; }
    mt19937 rng(24);
    for (int t = 0; t < 500; t++) {
        int sz = rng() % 12 + 1; vector<int> a(sz); for (auto& x : a) x = (rng() % 5 == 0) ? NUL : int(rng() % 21) - 8; if (a[0] == NUL) a[0] = 3;
        TreeNode* r = build(a);
        if (Solution().maxSumBST(r) != bruteAll(r)) { ok = false; cout << "FAIL 1373 brute\n"; break; }
    }
    if (ok) cout << "OK 1373\n";
}
