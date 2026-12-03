// LC 106 Construct Binary Tree from Inorder and Postorder Traversal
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
    int post = 0;                     // next root, reading postorder from the back
    TreeNode* build(vector<int>& postorder, int lo, int hi) {  // subtree uses inorder[lo..hi]
        if (lo > hi) return nullptr;
        int v = postorder[post--];    // postorder lists the root last
        TreeNode* node = new TreeNode(v);
        int mid = pos[v];
        node->right = build(postorder, mid + 1, hi);   // reading backwards: right subtree comes first
        node->left = build(postorder, lo, mid - 1);
        return node;
    }
public:
    TreeNode* buildTree(vector<int>& inorder, vector<int>& postorder) {
        for (int i = 0; i < (int)inorder.size(); i++) pos[inorder[i]] = i;
        post = (int)postorder.size() - 1;
        return build(postorder, 0, (int)inorder.size() - 1);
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
void ino(TreeNode* t, vector<int>& v) { if (!t) return; ino(t->left, v); v.push_back(t->val); ino(t->right, v); }
void posto(TreeNode* t, vector<int>& v) { if (!t) return; posto(t->left, v); posto(t->right, v); v.push_back(t->val); }
int main() {
    bool ok = true;
    {
        vector<int> i = {9,3,15,20,7}, p = {9,15,7,20,3};
        string got = ser(Solution().buildTree(i, p));
        if (got != "[3,9,20,null,null,15,7]") { ok = false; cout << "FAIL 106 ex1 got " << got << "\n"; }
    }
    {
        vector<int> i = {-1}, p = {-1};
        string got = ser(Solution().buildTree(i, p));
        if (got != "[-1]") { ok = false; cout << "FAIL 106 ex2 got " << got << "\n"; }
    }
    mt19937 rng(106);
    for (int t = 0; t < 400 && ok; t++) {
        int n = rng() % 12 + 1; vector<int> vals(n); iota(vals.begin(), vals.end(), -5); shuffle(vals.begin(), vals.end(), rng);
        vector<TreeNode*> nodes; for (int v : vals) nodes.push_back(new TreeNode(v));
        for (int k = 1; k < n; k++) {
            while (true) { TreeNode* par = nodes[rng() % k]; TreeNode*& slot = (rng() % 2) ? par->left : par->right; if (!slot) { slot = nodes[k]; break; } }
        }
        vector<int> i, p; ino(nodes[0], i); posto(nodes[0], p);
        if (ser(Solution().buildTree(i, p)) != ser(nodes[0])) { ok = false; cout << "FAIL 106 random\n"; }
    }
    if (ok) cout << "OK 106\n";
}
