// LC 2415 Reverse Odd Levels of Binary Tree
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
    TreeNode* reverseOddLevels(TreeNode* root) {
        if (root) go(root->left, root->right, 1);
        return root;
    }
private:
    // a and b are mirror positions on the same level (a from the left, b from the right)
    void go(TreeNode* a, TreeNode* b, int level) {
        if (!a) return;                              // perfect tree: a and b are null together
        if (level % 2 == 1) swap(a->val, b->val);    // reverse = swap every mirror pair
        go(a->left, b->right, level + 1);            // outer pair
        go(a->right, b->left, level + 1);            // inner pair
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
int main() {
    bool ok = true;
    auto chk = [&](vector<int> v, vector<int> exp) { if (ser(Solution().reverseOddLevels(build(v))) != exp) { ok = false; puts("FAIL 2415"); } };
    chk({2,3,5,8,13,21,34}, {2,5,3,8,13,21,34}); chk({7,13,11}, {7,11,13});
    chk({0,1,2,0,0,0,0,1,1,1,1,2,2,2,2}, {0,2,1,0,0,0,0,2,2,2,2,1,1,1,1}); chk({5}, {5});
    if (ok) puts("OK 2415");
}
