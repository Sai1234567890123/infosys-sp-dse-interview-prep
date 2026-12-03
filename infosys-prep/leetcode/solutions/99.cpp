// LC 99 Recover Binary Search Tree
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
    void recoverTree(TreeNode* root) {
        first = second = prev = nullptr;
        inorder(root);
        swap(first->val, second->val);
    }
private:
    TreeNode *first, *second, *prev;
    // inorder of a BST is sorted; a swap creates one or two "drops" prev->val > cur->val
    void inorder(TreeNode* t) {
        if (!t) return;
        inorder(t->left);
        if (prev && prev->val > t->val) {
            if (!first) first = prev;   // first drop: the bigger value is misplaced
            second = t;                 // last drop: the smaller value is misplaced
        }
        prev = t;
        inorder(t->right);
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
void inord(TreeNode* t, vector<TreeNode*>& v) { if (!t) return; inord(t->left, v); v.push_back(t); inord(t->right, v); }
int main() {
    bool ok = true;
    auto chk = [&](vector<int> in, vector<int> exp) { TreeNode* t = build(in); Solution().recoverTree(t); if (ser(t) != exp) { ok = false; printf("FAIL 99\n"); } };
    chk({1,3,NUL,NUL,2}, {3,1,NUL,NUL,2}); chk({3,1,4,NUL,NUL,2}, {2,1,4,NUL,NUL,3});
    mt19937 rng(9);
    for (int t = 0; t < 400; t++) {   // random shape, fill with sorted distinct values, swap two, recover
        int n = rng() % 8 + 2; TreeNode* r = randTree(rng, n, 0, 0); vector<TreeNode*> v; inord(r, v);
        for (int i = 0; i < n; i++) v[i]->val = i * 3 - 5;
        vector<int> good = ser(r); int a = rng() % n, b = rng() % n; if (a == b) b = (a + 1) % n; swap(v[a]->val, v[b]->val);
        Solution().recoverTree(r); if (ser(r) != good) { ok = false; printf("FAIL 99 random\n"); }
    }
    if (ok) puts("OK 99");
}
