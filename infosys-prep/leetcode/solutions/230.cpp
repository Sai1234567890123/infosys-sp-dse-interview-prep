// LC 230 Kth Smallest Element in a BST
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
    int kthSmallest(TreeNode* root, int k) {
        stack<TreeNode*> st;
        TreeNode* cur = root;
        while (true) {                       // iterative inorder = values in increasing order
            while (cur) { st.push(cur); cur = cur->left; }
            cur = st.top(); st.pop();
            if (--k == 0) return cur->val;   // k-th node visited
            cur = cur->right;
        }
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
    auto chk = [&](vector<int> v, int k, int exp) { int r = Solution().kthSmallest(build(v), k); if (r != exp) { ok = false; printf("FAIL 230 got %d exp %d\n", r, exp); } };
    chk({3,1,4,NUL,2}, 1, 1); chk({5,3,6,2,4,NUL,NUL,1}, 3, 3);
    for (int k = 1; k <= 6; k++) chk({5,3,6,2,4,NUL,NUL,1}, k, k);
    if (ok) puts("OK 230");
}
