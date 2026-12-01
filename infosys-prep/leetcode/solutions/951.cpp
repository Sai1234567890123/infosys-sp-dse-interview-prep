// LC 951 Flip Equivalent Binary Trees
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
    bool flipEquiv(TreeNode* root1, TreeNode* root2) {
        if (!root1 || !root2) return root1 == root2;      // both empty -> true
        if (root1->val != root2->val) return false;
        // either children match directly, or they match after a flip
        return (flipEquiv(root1->left, root2->left) && flipEquiv(root1->right, root2->right)) ||
               (flipEquiv(root1->left, root2->right) && flipEquiv(root1->right, root2->left));
    }
};
// ---- tests ----
const int NUL = INT_MIN;
TreeNode* build(const vector<int>& a) {
    if (a.empty() || a[0] == NUL) return nullptr;
    TreeNode* root = new TreeNode(a[0]); queue<TreeNode*> q; q.push(root); size_t i = 1;
    while (!q.empty() && i < a.size()) {
        TreeNode* u = q.front(); q.pop();
        if (i < a.size() && a[i] != NUL) { u->left = new TreeNode(a[i]); q.push(u->left); } i++;
        if (i < a.size() && a[i] != NUL) { u->right = new TreeNode(a[i]); q.push(u->right); } i++;
    }
    return root;
}
string canon(TreeNode* t) {           // brute: sort children by canonical string
    if (!t) return "#";
    string a = canon(t->left), b = canon(t->right); if (a > b) swap(a, b);
    return "(" + to_string(t->val) + a + b + ")";
}
TreeNode* randTree(mt19937& rng, vector<int>& vals, int sz) {
    if (sz == 0) return nullptr;
    TreeNode* t = new TreeNode(vals.back()); vals.pop_back();
    int l = rng() % sz; t->left = randTree(rng, vals, l); t->right = randTree(rng, vals, sz - 1 - l); return t;
}
TreeNode* copyFlip(TreeNode* t, mt19937& rng) {
    if (!t) return nullptr;
    TreeNode* c = new TreeNode(t->val, copyFlip(t->left, rng), copyFlip(t->right, rng));
    if (rng() % 2) swap(c->left, c->right);
    return c;
}
int main() {
    Solution sol; bool ok = true;
    ok &= sol.flipEquiv(build({1,2,3,4,5,6,NUL,NUL,NUL,7,8}), build({1,3,2,NUL,6,4,5,NUL,NUL,NUL,NUL,8,7})) == true;
    ok &= sol.flipEquiv(build({}), build({})) == true;
    ok &= sol.flipEquiv(build({}), build({1})) == false;
    mt19937 rng(97);
    for (int t = 0; t < 400 && ok; t++) {
        int sz = rng() % 7; vector<int> vals(10); iota(vals.begin(), vals.end(), 0); shuffle(vals.begin(), vals.end(), rng);
        vector<int> v2 = vals;
        TreeNode* a = randTree(rng, vals, sz);
        TreeNode* b = (rng() % 2) ? copyFlip(a, rng) : randTree(rng, v2, sz);
        if (sol.flipEquiv(a, b) != (canon(a) == canon(b))) ok = false;
    }
    puts(ok ? "OK 951" : "FAIL 951");
}
