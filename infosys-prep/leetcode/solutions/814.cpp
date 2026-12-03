// LC 814 Binary Tree Pruning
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
    TreeNode* pruneTree(TreeNode* root) {
        if (!root) return nullptr;
        // post-order: after pruning, a child that is still present contains a 1
        root->left = pruneTree(root->left);
        root->right = pruneTree(root->right);
        if (!root->left && !root->right && root->val == 0) return nullptr;   // subtree is all zeros
        return root;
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
bool has1(TreeNode* t) { return t && (t->val == 1 || has1(t->left) || has1(t->right)); }
TreeNode* brute(TreeNode* t) { if (!has1(t)) return nullptr; t->left = brute(t->left); t->right = brute(t->right); return t; }
int main() {
    bool ok = true;
    auto chk = [&](vector<int> in, vector<int> exp) { if (ser(Solution().pruneTree(build(in))) != exp) { ok = false; puts("FAIL 814"); } };
    chk({1,NUL,0,0,1}, {1,NUL,0,NUL,1}); chk({1,0,1,0,0,0,1}, {1,NUL,1,NUL,1}); chk({1,1,0,1,1,0,1,0}, {1,1,0,1,1,NUL,1});
    chk({0,0,0}, {});
    mt19937 rng(32);
    for (int t = 0; t < 400; t++) {
        TreeNode* a = randTree(rng, rng() % 12 + 1, 0, 1); TreeNode* b = build(ser(a));
        if (ser(Solution().pruneTree(a)) != ser(brute(b))) { ok = false; puts("FAIL 814 random"); }
    }
    if (ok) puts("OK 814");
}
