// LC 1302 Deepest Leaves Sum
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
    int deepestLeavesSum(TreeNode* root) {
        queue<TreeNode*> q; q.push(root);
        int sum = 0;
        while (!q.empty()) {
            sum = 0;                                  // restart for each level; the last level wins
            for (int sz = q.size(); sz > 0; sz--) {
                TreeNode* u = q.front(); q.pop();
                sum += u->val;
                if (u->left) q.push(u->left);
                if (u->right) q.push(u->right);
            }
        }
        return sum;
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
void dfs(TreeNode* t, int d, int& md, int& s) { if (!t) return; if (d > md) { md = d; s = 0; } if (d == md) s += t->val; dfs(t->left, d + 1, md, s); dfs(t->right, d + 1, md, s); }
int main() {
    bool ok = true;
    auto chk = [&](TreeNode* t, int exp) { int r = Solution().deepestLeavesSum(t); if (r != exp) { ok = false; printf("FAIL 1302 got %d exp %d\n", r, exp); } };
    chk(build({1,2,3,4,5,NUL,6,7,NUL,NUL,NUL,NUL,8}), 15); chk(build({6,7,8,2,7,1,3,9,NUL,1,4,NUL,NUL,NUL,5}), 19);
    mt19937 rng(31);
    for (int t = 0; t < 400; t++) { TreeNode* r = randTree(rng, rng() % 12 + 1, 1, 100); int md = -1, s = 0; dfs(r, 0, md, s); chk(r, s); }
    if (ok) puts("OK 1302");
}
