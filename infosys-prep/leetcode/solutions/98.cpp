// LC 98 Validate Binary Search Tree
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
    bool isValidBST(TreeNode* root) {
        return check(root, LLONG_MIN, LLONG_MAX);
    }
private:
    // every node must lie strictly inside (lo, hi) set by its ancestors
    bool check(TreeNode* t, long long lo, long long hi) {
        if (!t) return true;
        if (t->val <= lo || t->val >= hi) return false;
        return check(t->left, lo, t->val) && check(t->right, t->val, hi);   // long long avoids INT_MIN/INT_MAX edge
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
bool brute(TreeNode* t) { vector<int> v; function<void(TreeNode*)> in = [&](TreeNode* u) { if (!u) return; in(u->left); v.push_back(u->val); in(u->right); }; in(t);
    for (size_t i = 1; i < v.size(); i++) { if (v[i-1] >= v[i]) return false; }
    return true; }
int main() {
    bool ok = true;
    auto chk = [&](TreeNode* t, bool exp) { bool r = Solution().isValidBST(t); if (r != exp) { ok = false; printf("FAIL 98 got %d exp %d\n", r, exp); } };
    chk(build({2,1,3}), true); chk(build({5,1,4,NUL,NUL,3,6}), false);
    chk(new TreeNode(INT_MIN, nullptr, new TreeNode(INT_MAX)), true);
    mt19937 rng(8);
    for (int t = 0; t < 400; t++) { TreeNode* r = randTree(rng, rng() % 6 + 1, 0, 6); chk(r, brute(r)); }
    if (ok) puts("OK 98");
}
