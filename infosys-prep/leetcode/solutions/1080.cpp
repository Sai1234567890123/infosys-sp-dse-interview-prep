// LC 1080 Insufficient Nodes in Root to Leaf Paths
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
    // Returns the pruned subtree; limit is reduced by the path sum above this node.
    TreeNode* sufficientSubset(TreeNode* root, int limit) {
        if (!root) return nullptr;
        if (!root->left && !root->right)            // leaf: its single path sum decides
            return root->val < limit ? nullptr : root;
        root->left = sufficientSubset(root->left, limit - root->val);
        root->right = sufficientSubset(root->right, limit - root->val);
        // every path goes through a child; if no child survived, all paths are too small
        return (root->left || root->right) ? root : nullptr;
    }
};
// ---- tests ----
const int NUL = INT_MIN;
TreeNode* build(const vector<int>& a) {
    if (a.empty() || a[0] == NUL) return nullptr;
    TreeNode* r = new TreeNode(a[0]); queue<TreeNode*> q; q.push(r); size_t i = 1;
    while (!q.empty() && i < a.size()) {
        TreeNode* c = q.front(); q.pop();
        if (i < a.size() && a[i] != NUL) { c->left = new TreeNode(a[i]); q.push(c->left); } i++;
        if (i < a.size() && a[i] != NUL) { c->right = new TreeNode(a[i]); q.push(c->right); } i++;
    }
    return r;
}
vector<int> ser(TreeNode* r) {
    vector<int> out; if (!r) return out; queue<TreeNode*> q; q.push(r);
    while (!q.empty()) { TreeNode* c = q.front(); q.pop();
        if (!c) { out.push_back(NUL); continue; }
        out.push_back(c->val); q.push(c->left); q.push(c->right); }
    while (!out.empty() && out.back() == NUL) out.pop_back();
    return out;
}
// brute: a node is kept iff (sum root..node) + (best downward path to a leaf) >= limit
long long bestDown(TreeNode* n) {
    if (!n->left && !n->right) return n->val;
    long long b = LLONG_MIN;
    if (n->left) b = max(b, bestDown(n->left));
    if (n->right) b = max(b, bestDown(n->right));
    return n->val + b;
}
TreeNode* brute(TreeNode* n, long long above, int limit) {
    if (!n) return nullptr;
    if (above + bestDown(n) < limit) return nullptr;
    TreeNode* c = new TreeNode(n->val);
    c->left = brute(n->left, above + n->val, limit);
    c->right = brute(n->right, above + n->val, limit);
    return c;
}
int main() {
    bool ok = true; int N = NUL;
    vector<pair<pair<vector<int>, int>, vector<int>>> ex = {
        {{{1,2,3,4,-99,-99,7,8,9,-99,-99,12,13,-99,14}, 1}, {1,2,3,4,N,N,7,8,9,N,14}},
        {{{5,4,8,11,N,17,4,7,1,N,N,5,3}, 22}, {5,4,8,11,N,17,4,7,N,N,N,5}},
        {{{1,2,-3,-5,N,4,N}, -1}, {1,N,-3,4}},
    };
    for (auto& [in, exp] : ex) {
        Solution s; auto got = ser(s.sufficientSubset(build(in.first), in.second));
        if (got != exp) { ok = false; cout << "FAIL 1080 example\n"; }
    }
    mt19937 rng(27);
    for (int it = 0; it < 500 && ok; it++) {
        int n = rng() % 12 + 1; vector<int> a;
        for (int i = 0; i < n; i++) a.push_back(i && rng() % 4 == 0 ? NUL : (int)(rng() % 21) - 10);
        int lim = (int)(rng() % 41) - 20;
        TreeNode* t1 = build(a); TreeNode* t2 = build(a);
        auto exp = ser(brute(t2, 0, lim));
        Solution s; auto got = ser(s.sufficientSubset(t1, lim));
        if (got != exp) { ok = false; cout << "FAIL 1080 brute\n"; }
    }
    if (ok) cout << "OK 1080\n";
}
