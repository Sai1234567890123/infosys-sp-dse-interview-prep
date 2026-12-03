// LC 538 Convert BST to Greater Tree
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
    TreeNode* convertBST(TreeNode* root) {
        int sum = 0;   // running sum of all keys visited so far (all larger keys)
        go(root, sum);
        return root;
    }
private:
    // reverse in-order (right, node, left) visits keys from largest to smallest
    void go(TreeNode* t, int& sum) {
        if (!t) return;
        go(t->right, sum);
        sum += t->val;
        t->val = sum;
        go(t->left, sum);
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
TreeNode* ins(TreeNode* t, int v) { if (!t) return new TreeNode(v); if (v < t->val) t->left = ins(t->left, v); else t->right = ins(t->right, v); return t; }
void collect(TreeNode* t, vector<int>& v) { if (!t) return; v.push_back(t->val); collect(t->left, v); collect(t->right, v); }
int main() {
    bool ok = true;
    auto chk = [&](vector<int> in, vector<int> exp) { if (ser(Solution().convertBST(build(in))) != exp) { ok = false; puts("FAIL 538"); } };
    chk({4,1,6,0,2,5,7,NUL,NUL,NUL,3,NUL,NUL,NUL,8}, {30,36,21,36,35,26,15,NUL,NUL,NUL,33,NUL,NUL,NUL,8});
    chk({0,NUL,1}, {1,NUL,1});
    mt19937 rng(7);
    for (int t = 0; t < 300; t++) {
        vector<int> vals(41); iota(vals.begin(), vals.end(), -20); shuffle(vals.begin(), vals.end(), rng); vals.resize(rng() % 12);
        TreeNode* a = nullptr; TreeNode* b = nullptr; for (int v : vals) { a = ins(a, v); b = ins(b, v); }
        // brute: compute each new value directly on copy b, then compare level orders
        vector<int> all; collect(b, all);
        function<void(TreeNode*)> f = [&](TreeNode* u) { if (!u) return; int s = 0; for (int x : all) if (x >= u->val) s += x; u->val = s; f(u->left); f(u->right); };
        f(b);
        if (ser(Solution().convertBST(a)) != ser(b)) { ok = false; puts("FAIL 538 random"); }
    }
    if (ok) puts("OK 538");
}
