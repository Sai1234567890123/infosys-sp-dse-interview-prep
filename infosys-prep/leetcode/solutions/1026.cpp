// LC 1026 Maximum Difference Between Node and Ancestor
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
    int maxAncestorDiff(TreeNode* root) {
        return dfs(root, root->val, root->val);
    }
private:
    // lo/hi = min and max value on the path from the root down to t
    int dfs(TreeNode* t, int lo, int hi) {
        if (!t) return hi - lo;           // path complete: best difference on this path
        lo = min(lo, t->val);
        hi = max(hi, t->val);
        return max(dfs(t->left, lo, hi), dfs(t->right, lo, hi));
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
int brute(TreeNode* t) { if (!t) return 0; int best = 0;
    function<void(TreeNode*)> f = [&](TreeNode* u) { if (!u) return; best = max(best, abs(u->val - t->val)); f(u->left); f(u->right); };
    f(t); return max({best, brute(t->left), brute(t->right)}); }
int main() {
    bool ok = true;
    auto chk = [&](TreeNode* t, int exp) { int r = Solution().maxAncestorDiff(t); if (r != exp) { ok = false; printf("FAIL 1026 got %d exp %d\n", r, exp); } };
    chk(build({8,3,10,1,6,NUL,14,NUL,NUL,4,7,13}), 7); chk(build({1,NUL,2,NUL,0,3}), 3);
    mt19937 rng(18);
    for (int t = 0; t < 400; t++) { TreeNode* r = randTree(rng, rng() % 10 + 2, 0, 20); chk(r, brute(r)); }
    if (ok) puts("OK 1026");
}
