// LC 606 Construct String from Binary Tree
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
    void build(TreeNode* node, string& out) {       // preorder, appending to one string (no copies)
        out += to_string(node->val);
        if (!node->left && !node->right) return;    // leaf: no brackets at all
        out += '(';
        if (node->left) build(node->left, out);     // empty "()" is kept when only the right child exists
        out += ')';
        if (node->right) { out += '('; build(node->right, out); out += ')'; }   // empty right child is omitted
    }
public:
    string tree2str(TreeNode* root) {
        string out;
        build(root, out);
        return out;
    }
};
// ---- tests ----
const int NUL = INT_MIN;
TreeNode* buildTree(const vector<int>& v) {   // LeetCode level-order format, NUL = null
    if (v.empty() || v[0] == NUL) return nullptr;
    TreeNode* root = new TreeNode(v[0]); queue<TreeNode*> q; q.push(root); size_t i = 1;
    while (!q.empty() && i < v.size()) {
        TreeNode* cur = q.front(); q.pop();
        if (i < v.size() && v[i] != NUL) { cur->left = new TreeNode(v[i]); q.push(cur->left); } i++;
        if (i < v.size() && v[i] != NUL) { cur->right = new TreeNode(v[i]); q.push(cur->right); } i++;
    }
    return root;
}
int main() {
    bool ok = true;
    ok &= Solution().tree2str(buildTree({1,2,3,4})) == "1(2(4))(3)";
    ok &= Solution().tree2str(buildTree({1,2,3,NUL,4})) == "1(2()(4))(3)";
    ok &= Solution().tree2str(buildTree({-5})) == "-5";
    ok &= Solution().tree2str(buildTree({1,NUL,2,NUL,3})) == "1()(2()(3))";
    cout << (ok ? "OK 606" : "FAIL 606") << "\n";
}
