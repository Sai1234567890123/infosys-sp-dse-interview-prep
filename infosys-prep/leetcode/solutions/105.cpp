// LC 105 Construct Binary Tree from Preorder and Inorder Traversal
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
    unordered_map<int, int> pos;      // value -> index in inorder
    int pre = 0;                      // next root to take from preorder
    TreeNode* build(vector<int>& preorder, int lo, int hi) {   // subtree uses inorder[lo..hi]
        if (lo > hi) return nullptr;
        int v = preorder[pre++];      // preorder lists the root first
        TreeNode* node = new TreeNode(v);
        int mid = pos[v];             // left of mid = left subtree, right of mid = right subtree
        node->left = build(preorder, lo, mid - 1);    // left subtree comes next in preorder
        node->right = build(preorder, mid + 1, hi);
        return node;
    }
public:
    TreeNode* buildTree(vector<int>& preorder, vector<int>& inorder) {
        for (int i = 0; i < (int)inorder.size(); i++) pos[inorder[i]] = i;
        pre = 0;
        return build(preorder, 0, (int)inorder.size() - 1);
    }
};
// ---- tests ----
string ser(TreeNode* root) {   // LeetCode level-order format
    vector<string> out; queue<TreeNode*> q; q.push(root);
    while (!q.empty()) {
        TreeNode* c = q.front(); q.pop();
        if (!c) { out.push_back("null"); continue; }
        out.push_back(to_string(c->val)); q.push(c->left); q.push(c->right);
    }
    while (!out.empty() && out.back() == "null") out.pop_back();
    string s = "["; for (size_t i = 0; i < out.size(); i++) s += (i ? "," : "") + out[i]; return s + "]";
}
void preo(TreeNode* t, vector<int>& v) { if (!t) return; v.push_back(t->val); preo(t->left, v); preo(t->right, v); }
void ino(TreeNode* t, vector<int>& v) { if (!t) return; ino(t->left, v); v.push_back(t->val); ino(t->right, v); }
int main() {
    bool ok = true;
    {
        vector<int> p = {3,9,20,15,7}, i = {9,3,15,20,7};
        string got = ser(Solution().buildTree(p, i));
        if (got != "[3,9,20,null,null,15,7]") { ok = false; cout << "FAIL 105 ex1 got " << got << "\n"; }
    }
    {
        vector<int> p = {-1}, i = {-1};
        string got = ser(Solution().buildTree(p, i));
        if (got != "[-1]") { ok = false; cout << "FAIL 105 ex2 got " << got << "\n"; }
    }
    // round trip: random tree -> traversals -> rebuild -> same tree
    mt19937 rng(105);
    for (int t = 0; t < 400 && ok; t++) {
        int n = rng() % 12 + 1; vector<int> vals(n); iota(vals.begin(), vals.end(), -5); shuffle(vals.begin(), vals.end(), rng);
        vector<TreeNode*> nodes; for (int v : vals) nodes.push_back(new TreeNode(v));
        for (int k = 1; k < n; k++) {   // attach node k to a free child slot of a random earlier node
            while (true) { TreeNode* par = nodes[rng() % k]; TreeNode*& slot = (rng() % 2) ? par->left : par->right; if (!slot) { slot = nodes[k]; break; } }
        }
        vector<int> p, i; preo(nodes[0], p); ino(nodes[0], i);
        if (ser(Solution().buildTree(p, i)) != ser(nodes[0])) { ok = false; cout << "FAIL 105 random\n"; }
    }
    if (ok) cout << "OK 105\n";
}
