// LC 236 Lowest Common Ancestor of a Binary Tree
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
        if (root == nullptr || root == p || root == q) return root;   // found one (or nothing)
        TreeNode* l = lowestCommonAncestor(root->left, p, q);
        TreeNode* r = lowestCommonAncestor(root->right, p, q);
        if (l && r) return root;     // p and q are in different subtrees -> root is the LCA
        return l ? l : r;            // both on one side (or only one found so far)
    }
};
// ---- tests ----
const int NUL = INT_MIN;
TreeNode* build(const vector<int>& a, map<int, TreeNode*>& byVal) {
    if (a.empty() || a[0] == NUL) return nullptr;
    TreeNode* root = new TreeNode(a[0]); byVal[a[0]] = root;
    queue<TreeNode*> qu; qu.push(root); size_t i = 1;
    while (!qu.empty() && i < a.size()) {
        TreeNode* t = qu.front(); qu.pop();
        if (i < a.size() && a[i] != NUL) { t->left = new TreeNode(a[i]); byVal[a[i]] = t->left; qu.push(t->left); } i++;
        if (i < a.size() && a[i] != NUL) { t->right = new TreeNode(a[i]); byVal[a[i]] = t->right; qu.push(t->right); } i++;
    }
    return root;
}
bool pathTo(TreeNode* r, TreeNode* x, vector<TreeNode*>& path) {
    if (!r) return false;
    path.push_back(r);
    if (r == x) return true;
    if (pathTo(r->left, x, path) || pathTo(r->right, x, path)) return true;
    path.pop_back();
    return false;
}
int main() {
    bool ok = true;
    vector<int> t1{3,5,1,6,2,0,8,NUL,NUL,7,4};
    { map<int, TreeNode*> m; TreeNode* r = build(t1, m); ok &= Solution().lowestCommonAncestor(r, m[5], m[1])->val == 3; }
    { map<int, TreeNode*> m; TreeNode* r = build(t1, m); ok &= Solution().lowestCommonAncestor(r, m[5], m[4])->val == 5; }
    { map<int, TreeNode*> m; TreeNode* r = build({1,2}, m); ok &= Solution().lowestCommonAncestor(r, m[1], m[2])->val == 1; }
    mt19937 rng(236);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 2 + rng() % 12; vector<int> a; int v = 0;
        for (int k = 0; k < 2 * n; k++) a.push_back(k == 0 || rng() % 4 ? v++ : NUL);
        map<int, TreeNode*> m; TreeNode* r = build(a, m); if (m.size() < 2) continue;
        vector<int> keys; for (auto &kv : m) keys.push_back(kv.first); shuffle(keys.begin(), keys.end(), rng);
        TreeNode *p = m[keys[0]], *q = m[keys[1]];
        vector<TreeNode*> pp, pq; pathTo(r, p, pp); pathTo(r, q, pq);
        TreeNode* exp = nullptr; for (size_t k = 0; k < min(pp.size(), pq.size()) && pp[k] == pq[k]; k++) exp = pp[k];
        if (Solution().lowestCommonAncestor(r, p, q) != exp) ok = false;
    }
    cout << (ok ? "OK 236" : "FAIL 236") << "\n";
}
