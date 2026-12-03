// LC 662 Maximum Width of Binary Tree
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
    int widthOfBinaryTree(TreeNode* root) {
        // heap numbering: children of index i are 2i and 2i+1
        queue<pair<TreeNode*, unsigned long long>> q; q.push({root, 0});
        unsigned long long best = 0;
        while (!q.empty()) {
            int sz = q.size();
            unsigned long long first = q.front().second, last = first;
            for (int k = 0; k < sz; k++) {
                auto [u, idx] = q.front(); q.pop();
                idx -= first;                    // re-base each level at 0 so indexes stay small
                last = idx;
                if (u->left) q.push({u->left, 2 * idx});
                if (u->right) q.push({u->right, 2 * idx + 1});
            }
            best = max(best, last + 1);
        }
        return (int)best;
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
    auto chk = [&](TreeNode* t, int exp) { int r = Solution().widthOfBinaryTree(t); if (r != exp) { ok = false; printf("FAIL 662 got %d exp %d\n", r, exp); } };
    chk(build({1,3,2,5,3,NUL,9}), 4); chk(build({1,3,2,5,NUL,NUL,9,6,NUL,7}), 7); chk(build({1,3,2,5}), 2);
    // deep chain zig-zag: indices would overflow without re-basing
    TreeNode* root = new TreeNode(0); TreeNode* a = root; TreeNode* b = root;
    root->left = new TreeNode(0); root->right = new TreeNode(0); a = root->left; b = root->right;
    for (int i = 0; i < 1400; i++) { a->left = new TreeNode(0); a = a->left; b->right = new TreeNode(0); b = b->right; }
    mt19937 rng(9);
    for (int t = 0; t < 400; t++) {   // brute: absolute heap indexes, small trees (depth < 60)
        TreeNode* r = randTree(rng, rng() % 12 + 1, 0, 5);
        map<int, pair<long long,long long>> mm;
        function<void(TreeNode*, int, long long)> f = [&](TreeNode* u, int d, long long i) { if (!u) return;
            if (!mm.count(d)) mm[d] = {i, i}; else { mm[d].first = min(mm[d].first, i); mm[d].second = max(mm[d].second, i); }
            f(u->left, d + 1, 2 * i); f(u->right, d + 1, 2 * i + 1); };
        f(r, 0, 1); long long b2 = 0; for (auto& [d, p] : mm) b2 = max(b2, p.second - p.first + 1);
        chk(r, (int)b2);
    }
    Solution().widthOfBinaryTree(root);   // must not crash / overflow-UB
    if (ok) puts("OK 662");
}
