// LC 1372 Longest ZigZag Path in a Binary Tree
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
    int best = 0;
    // l = length of the zigzag ending at node whose last move was "go left" into node,
    // r = same for "go right" into node
    void dfs(TreeNode* node, int l, int r) {
        if (!node) return;
        best = max(best, max(l, r));
        dfs(node->left, r + 1, 0);    // going left continues a path that last went right
        dfs(node->right, 0, l + 1);   // going right continues a path that last went left
    }
public:
    int longestZigZag(TreeNode* root) {
        best = 0;
        dfs(root, 0, 0);
        return best;
    }
};
// ---- tests ----
const int NUL = INT_MIN;
TreeNode* build(vector<int> v) {
    if (v.empty() || v[0] == NUL) return nullptr;
    TreeNode* root = new TreeNode(v[0]); queue<TreeNode*> q; q.push(root); size_t i = 1;
    while (!q.empty() && i < v.size()) {
        TreeNode* c = q.front(); q.pop();
        if (i < v.size() && v[i] != NUL) { c->left = new TreeNode(v[i]); q.push(c->left); } i++;
        if (i < v.size() && v[i] != NUL) { c->right = new TreeNode(v[i]); q.push(c->right); } i++;
    }
    return root;
}
int walk(TreeNode* n, bool goLeft) { int len = 0; while (true) { n = goLeft ? n->left : n->right; if (!n) return len; len++; goLeft = !goLeft; } }
int brute(TreeNode* n) { if (!n) return 0; return max({walk(n, true), walk(n, false), brute(n->left), brute(n->right)}); }
int main() {
    Solution sol; bool ok = true;
    ok &= sol.longestZigZag(build({1,NUL,1,1,1,NUL,NUL,1,1,NUL,1,NUL,NUL,NUL,1})) == 3;
    ok &= sol.longestZigZag(build({1,1,1,NUL,1,NUL,NUL,1,1,NUL,1})) == 4;
    ok &= sol.longestZigZag(build({1})) == 0;
    mt19937 rng(31);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 20 + 1; vector<int> v(n, 1); for (int i = 1; i < n; i++) if (rng() % 3 == 0) v[i] = NUL;
        TreeNode* r = build(v);
        if (sol.longestZigZag(r) != brute(r)) ok = false;
    }
    puts(ok ? "OK 1372" : "FAIL 1372");
}
