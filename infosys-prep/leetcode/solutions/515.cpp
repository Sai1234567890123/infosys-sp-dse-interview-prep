// LC 515 Find Largest Value in Each Tree Row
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
    vector<int> largestValues(TreeNode* root) {
        vector<int> res;
        if (!root) return res;
        queue<TreeNode*> q; q.push(root);
        while (!q.empty()) {
            int best = INT_MIN;                       // values can be INT_MIN itself, so start there
            for (int sz = q.size(); sz > 0; sz--) {   // process exactly one level
                TreeNode* u = q.front(); q.pop();
                best = max(best, u->val);
                if (u->left) q.push(u->left);
                if (u->right) q.push(u->right);
            }
            res.push_back(best);
        }
        return res;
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
void dfs(TreeNode* t, int d, vector<int>& r) { if (!t) return; if ((int)r.size() == d) r.push_back(t->val); else r[d] = max(r[d], t->val); dfs(t->left, d + 1, r); dfs(t->right, d + 1, r); }
int main() {
    bool ok = true;
    auto chk = [&](TreeNode* t, vector<int> exp) { if (Solution().largestValues(t) != exp) { ok = false; puts("FAIL 515"); } };
    chk(build({1,3,2,5,3,NUL,9}), {1,3,9}); chk(build({1,2,3}), {1,3}); chk(nullptr, {});
    mt19937 rng(6);
    for (int t = 0; t < 400; t++) { TreeNode* r = randTree(rng, rng() % 12, -20, 20); vector<int> e; dfs(r, 0, e); chk(r, e); }
    if (ok) puts("OK 515");
}
