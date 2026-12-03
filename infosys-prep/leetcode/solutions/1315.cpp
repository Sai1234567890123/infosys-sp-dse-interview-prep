// LC 1315 Sum of Nodes with Even-Valued Grandparent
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
    int sumEvenGrandparent(TreeNode* root) {
        return dfs(root, 1, 1);   // fake odd parent and grandparent above the root
    }
private:
    int dfs(TreeNode* t, int parent, int grand) {
        if (!t) return 0;
        int self = (grand % 2 == 0) ? t->val : 0;           // grandparent value is passed down
        return self + dfs(t->left, t->val, parent) + dfs(t->right, t->val, parent);
    }
};
// ---- tests ----
const int NUL = INT_MIN;
TreeNode* build(vector<int> v) {   // LeetCode level-order format, NUL = null
    if (v.empty() || v[0] == NUL) return nullptr;
    TreeNode* root = new TreeNode(v[0]); queue<TreeNode*> q; q.push(root); size_t i = 1;
    while (!q.empty() && i < v.size()) { TreeNode* u = q.front(); q.pop();
        if (i < v.size() && v[i] != NUL) { u->left = new TreeNode(v[i]); q.push(u->left); } i++;
        if (i < v.size() && v[i] != NUL) { u->right = new TreeNode(v[i]); q.push(u->right); } i++; }
    return root;
}
vector<int> ser(TreeNode* root) {   // back to level-order, trailing nulls removed
    vector<int> r; queue<TreeNode*> q; q.push(root);
    while (!q.empty()) { TreeNode* u = q.front(); q.pop(); if (!u) { r.push_back(NUL); continue; } r.push_back(u->val); q.push(u->left); q.push(u->right); }
    while (!r.empty() && r.back() == NUL) r.pop_back();
    return r;
}
TreeNode* randTree(mt19937& rng, int n, int lo, int hi) {   // random shape, values in [lo,hi]
    if (n == 0) return nullptr;
    int L = rng() % n; TreeNode* t = new TreeNode(lo + (int)(rng() % (hi - lo + 1)));
    t->left = randTree(rng, L, lo, hi); t->right = randTree(rng, n - 1 - L, lo, hi); return t;
}
int brute(TreeNode* t) { if (!t) return 0; int s = 0;
    if (t->val % 2 == 0) for (TreeNode* c : {t->left, t->right}) if (c) { if (c->left) s += c->left->val; if (c->right) s += c->right->val; }
    return s + brute(t->left) + brute(t->right); }
int main() {
    bool ok = true;
    auto chk = [&](TreeNode* t, int exp) { int r = Solution().sumEvenGrandparent(t); if (r != exp) { ok = false; printf("FAIL 1315 got %d exp %d\n", r, exp); } };
    chk(build({6,7,8,2,7,1,3,9,NUL,1,4,NUL,NUL,NUL,5}), 18); chk(build({1}), 0);
    mt19937 rng(19);
    for (int t = 0; t < 400; t++) { TreeNode* r = randTree(rng, rng() % 12 + 1, 1, 10); chk(r, brute(r)); }
    if (ok) puts("OK 1315");
}
