// LC 337 House Robber III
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
    // returns {best if node is robbed, best if node is skipped}
    pair<int, int> go(TreeNode* node) {
        if (!node) return {0, 0};
        auto [lRob, lSkip] = go(node->left);
        auto [rRob, rSkip] = go(node->right);
        int rob = node->val + lSkip + rSkip;                     // children must be skipped
        int skip = max(lRob, lSkip) + max(rRob, rSkip);          // children are free to choose
        return {rob, skip};
    }
public:
    int rob(TreeNode* root) {
        auto [a, b] = go(root);
        return max(a, b);
    }
};
// ---- tests ----
const int NUL = INT_MIN;
TreeNode* buildTree(vector<int> v) {
    if (v.empty() || v[0] == NUL) return nullptr;
    TreeNode* root = new TreeNode(v[0]); queue<TreeNode*> q; q.push(root); size_t i = 1;
    while (!q.empty() && i < v.size()) { TreeNode* c = q.front(); q.pop();
        if (i < v.size() && v[i] != NUL) { c->left = new TreeNode(v[i]); q.push(c->left); } i++;
        if (i < v.size() && v[i] != NUL) { c->right = new TreeNode(v[i]); q.push(c->right); } i++; }
    return root;
}
int brute(TreeNode* r, bool parentRobbed) {
    if (!r) return 0;
    int s = brute(r->left, false) + brute(r->right, false);
    if (!parentRobbed) s = max(s, r->val + brute(r->left, true) + brute(r->right, true));
    return s;
}
int main() {
    bool ok = true;
    ok &= Solution().rob(buildTree({3,2,3,NUL,3,NUL,1})) == 7;
    ok &= Solution().rob(buildTree({3,4,5,1,3,NUL,1})) == 9;
    mt19937 rng(26);
    for (int t = 0; t < 300 && ok; t++) { int n = 1 + rng() % 12; vector<int> v(n); for (auto& x : v) x = (rng() % 4 == 0) ? NUL : (int)(rng() % 10); v[0] = rng() % 10;
        TreeNode* r = buildTree(v); ok &= Solution().rob(r) == brute(r, false); }
    puts(ok ? "OK 337" : "FAIL 337");
}
