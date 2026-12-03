// LC 655 Print Binary Tree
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
    vector<vector<string>> printTree(TreeNode* root) {
        int h = height(root) - 1;                 // height counted in edges
        int m = h + 1, n = (1 << (h + 1)) - 1;
        vector<vector<string>> res(m, vector<string>(n, ""));
        place(root, res, 0, (n - 1) / 2, h);
        return res;
    }
private:
    int height(TreeNode* t) { return t ? 1 + max(height(t->left), height(t->right)) : 0; }
    // children sit 2^(h-r-1) columns to the left / right of the parent
    void place(TreeNode* t, vector<vector<string>>& res, int r, int c, int h) {
        if (!t) return;
        res[r][c] = to_string(t->val);
        if (r == h) return;
        int off = 1 << (h - r - 1);
        place(t->left, res, r + 1, c - off, h);
        place(t->right, res, r + 1, c + off, h);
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
    auto chk = [&](vector<int> in, vector<vector<string>> exp) { if (Solution().printTree(build(in)) != exp) { ok = false; puts("FAIL 655"); } };
    chk({1,2}, {{"","1",""},{"2","",""}});
    chk({1,2,3,NUL,4}, {{"","","","1","","",""},{"","2","","","","3",""},{"","","4","","","",""}});
    chk({5}, {{"5"}});
    if (ok) puts("OK 655");
}
