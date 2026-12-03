// LC 623 Add One Row to Tree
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
    TreeNode* addOneRow(TreeNode* root, int val, int depth) {
        if (depth == 1) return new TreeNode(val, root, nullptr);   // new root, old tree goes left
        queue<TreeNode*> q; q.push(root);
        for (int d = 1; d < depth - 1; d++) {   // walk down to level depth-1
            for (int sz = q.size(); sz > 0; sz--) {
                TreeNode* u = q.front(); q.pop();
                if (u->left) q.push(u->left);
                if (u->right) q.push(u->right);
            }
        }
        while (!q.empty()) {                     // every node at depth-1 gets two new children
            TreeNode* u = q.front(); q.pop();
            u->left = new TreeNode(val, u->left, nullptr);
            u->right = new TreeNode(val, nullptr, u->right);
        }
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
int height(TreeNode* t) { return t ? 1 + max(height(t->left), height(t->right)) : 0; }
TreeNode* bruteAdd(TreeNode* t, int v, int d, bool isLeft) {   // recursive alternative
    if (d == 1) return isLeft ? new TreeNode(v, t, nullptr) : new TreeNode(v, nullptr, t);
    if (!t) return nullptr;
    t->left = bruteAdd(t->left, v, d - 1, true); t->right = bruteAdd(t->right, v, d - 1, false); return t;
}
int main() {
    bool ok = true;
    auto chk = [&](vector<int> in, int v, int d, vector<int> exp) { if (ser(Solution().addOneRow(build(in), v, d)) != exp) { ok = false; puts("FAIL 623"); } };
    chk({4,2,6,3,1,5}, 1, 2, {4,1,1,2,NUL,NUL,6,3,1,5});
    chk({4,2,NUL,3,1}, 1, 3, {4,2,NUL,1,1,3,NUL,NUL,1});
    mt19937 rng(8);
    for (int t = 0; t < 400; t++) {
        TreeNode* a = randTree(rng, rng() % 10 + 1, 0, 9); 
        vector<int> s = ser(a); TreeNode* b = build(s);
        int d = rng() % (height(a) + 1) + 1;
        if (ser(Solution().addOneRow(a, 50, d)) != ser(bruteAdd(b, 50, d, true))) { ok = false; puts("FAIL 623 random"); }
    }
    if (ok) puts("OK 623");
}
