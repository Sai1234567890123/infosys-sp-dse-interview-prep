// LC 669 Trim a Binary Search Tree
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
    TreeNode* trimBST(TreeNode* root, int low, int high) {
        if (!root) return nullptr;
        // node too small: it and its whole left subtree go, answer lies in the right subtree
        if (root->val < low) return trimBST(root->right, low, high);
        // node too big: it and its whole right subtree go
        if (root->val > high) return trimBST(root->left, low, high);
        root->left = trimBST(root->left, low, high);
        root->right = trimBST(root->right, low, high);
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
TreeNode* ins(TreeNode* t, int v) { if (!t) return new TreeNode(v); if (v < t->val) t->left = ins(t->left, v); else t->right = ins(t->right, v); return t; }
void pre(TreeNode* t, vector<int>& v) { if (!t) return; v.push_back(t->val); pre(t->left, v); pre(t->right, v); }
int main() {
    bool ok = true;
    auto chk = [&](vector<int> in, int lo, int hi, vector<int> exp) { if (ser(Solution().trimBST(build(in), lo, hi)) != exp) { ok = false; puts("FAIL 669"); } };
    chk({1,0,2}, 1, 2, {1,NUL,2}); chk({3,0,4,NUL,2,NUL,NUL,1}, 1, 3, {3,2,NUL,1});
    mt19937 rng(10);
    for (int t = 0; t < 400; t++) {
        vector<int> vals(30); iota(vals.begin(), vals.end(), 0); shuffle(vals.begin(), vals.end(), rng); vals.resize(rng() % 12 + 1);
        TreeNode* a = nullptr; for (int v : vals) a = ins(a, v);
        int lo = rng() % 30, hi = lo + rng() % 15;
        // brute: re-insert the kept keys in original preorder order -> same induced structure
        vector<int> p; pre(a, p); TreeNode* b = nullptr; for (int v : p) if (v >= lo && v <= hi) b = ins(b, v);
        if (ser(Solution().trimBST(a, lo, hi)) != ser(b)) { ok = false; puts("FAIL 669 random"); }
    }
    if (ok) puts("OK 669");
}
