// LC 1325 Delete Leaves With a Given Value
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
    TreeNode* removeLeafNodes(TreeNode* root, int target) {
        if (!root) return nullptr;
        // post-order: fix the children first, so a parent that just became a leaf is seen as one
        root->left = removeLeafNodes(root->left, target);
        root->right = removeLeafNodes(root->right, target);
        if (!root->left && !root->right && root->val == target) return nullptr;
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
bool removeOnce(TreeNode*& t, int target) {   // brute: delete current target leaves, one round
    if (!t) return false;
    if (!t->left && !t->right) { if (t->val == target) { t = nullptr; return true; } return false; }
    bool a = removeOnce(t->left, target), b = removeOnce(t->right, target); return a || b;
}
int main() {
    bool ok = true;
    auto chk = [&](vector<int> in, int tg, vector<int> exp) { if (ser(Solution().removeLeafNodes(build(in), tg)) != exp) { ok = false; puts("FAIL 1325"); } };
    chk({1,2,3,2,NUL,2,4}, 2, {1,NUL,3,NUL,4}); chk({1,3,3,3,2}, 3, {1,3,NUL,NUL,2}); chk({1,2,NUL,2,NUL,2}, 2, {1});
    chk({1,1,1}, 1, {});
    mt19937 rng(30);
    for (int t = 0; t < 400; t++) {
        TreeNode* a = randTree(rng, rng() % 12 + 1, 1, 3); TreeNode* b = build(ser(a));
        while (removeOnce(b, 2)) {}
        if (ser(Solution().removeLeafNodes(a, 2)) != ser(b)) { ok = false; puts("FAIL 1325 random"); }
    }
    if (ok) puts("OK 1325");
}
