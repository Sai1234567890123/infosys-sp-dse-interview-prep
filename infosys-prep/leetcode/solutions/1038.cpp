// LC 1038 Binary Search Tree to Greater Sum Tree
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
    int run = 0;                 // sum of every key visited so far = sum of keys greater than the current one
    void go(TreeNode* node) {
        if (!node) return;
        go(node->right);         // reverse in-order: largest keys first
        run += node->val;
        node->val = run;         // original key + all greater keys
        go(node->left);
    }
public:
    TreeNode* bstToGst(TreeNode* root) {
        run = 0;
        go(root);
        return root;
    }
};
// ---- tests ----
TreeNode* build(const string& s) {   // LeetCode level-order string -> tree
    vector<string> tok; string cur;
    for (char c : s) {
        if (c == '[' || c == ']' || c == ' ') continue;
        if (c == ',') { tok.push_back(cur); cur.clear(); } else cur += c;
    }
    if (!cur.empty()) tok.push_back(cur);
    if (tok.empty() || tok[0] == "null") return nullptr;
    TreeNode* root = new TreeNode(stoi(tok[0]));
    queue<TreeNode*> q; q.push(root); size_t i = 1;
    while (!q.empty() && i < tok.size()) {
        TreeNode* n = q.front(); q.pop();
        if (i < tok.size() && tok[i] != "null") { n->left = new TreeNode(stoi(tok[i])); q.push(n->left); } i++;
        if (i < tok.size() && tok[i] != "null") { n->right = new TreeNode(stoi(tok[i])); q.push(n->right); } i++;
    }
    return root;
}
string ser(TreeNode* root) {         // tree -> LeetCode level-order string
    vector<string> out; queue<TreeNode*> q; q.push(root);
    while (!q.empty()) {
        TreeNode* n = q.front(); q.pop();
        if (!n) { out.push_back("null"); continue; }
        out.push_back(to_string(n->val)); q.push(n->left); q.push(n->right);
    }
    while (!out.empty() && out.back() == "null") out.pop_back();
    string s = "[";
    for (size_t i = 0; i < out.size(); i++) { if (i) s += ","; s += out[i]; }
    return s + "]";
}
TreeNode* randTree(mt19937& rng, const vector<int>& vals) {  // random shape, given values
    vector<TreeNode*> nodes{new TreeNode(vals[0])};
    for (size_t i = 1; i < vals.size(); i++) {
        while (true) {
            TreeNode* p = nodes[rng() % nodes.size()];
            TreeNode*& slot = (rng() % 2) ? p->left : p->right;
            if (!slot) { slot = new TreeNode(vals[i]); nodes.push_back(slot); break; }
        }
    }
    return nodes[0];
}
TreeNode* insertBST(TreeNode* r, int v) {
    if (!r) return new TreeNode(v);
    if (v < r->val) r->left = insertBST(r->left, v); else r->right = insertBST(r->right, v);
    return r;
}
void inorder(TreeNode* r, vector<int>& out) { if (!r) return; inorder(r->left, out); out.push_back(r->val); inorder(r->right, out); }
int main() {
    bool ok = true;
    ok &= ser(Solution().bstToGst(build("[4,1,6,0,2,5,7,null,null,null,3,null,null,null,8]"))) == "[30,36,21,36,35,26,15,null,null,null,33,null,null,null,8]";
    ok &= ser(Solution().bstToGst(build("[0,null,1]"))) == "[1,null,1]";
    mt19937 rng(7);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 1 + rng() % 15;
        vector<int> vals(101); iota(vals.begin(), vals.end(), 0); shuffle(vals.begin(), vals.end(), rng); vals.resize(n);
        TreeNode* r = nullptr; for (int v : vals) r = insertBST(r, v);
        vector<int> before; inorder(r, before);
        vector<int> want(before.size());
        for (size_t i = 0; i < before.size(); i++) { int s = 0; for (int v : before) if (v >= before[i]) s += v; want[i] = s; }
        vector<int> after; inorder(Solution().bstToGst(r), after);
        if (after != want) ok = false;
    }
    cout << (ok ? "OK 1038" : "FAIL 1038") << "\n";
}
