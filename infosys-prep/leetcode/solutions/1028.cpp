// LC 1028 Recover a Tree From Preorder Traversal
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
    TreeNode* recoverFromPreorder(string traversal) {
        vector<TreeNode*> path;                   // path[d] = current node at depth d (root..last node)
        int i = 0, n = traversal.size();
        while (i < n) {
            int depth = 0;
            while (i < n && traversal[i] == '-') { depth++; i++; }    // count dashes
            long long v = 0;
            while (i < n && isdigit(traversal[i])) v = v * 10 + (traversal[i++] - '0');
            TreeNode* node = new TreeNode((int)v);
            path.resize(depth);                   // pop back up to this node's parent (depth - 1)
            if (!path.empty()) {
                TreeNode* parent = path.back();
                if (!parent->left) parent->left = node;   // the only child is always the left one
                else parent->right = node;
            }
            path.push_back(node);
        }
        return path[0];
    }
};
// ---- tests ----
vector<string> levelOrder(TreeNode* root) {           // LeetCode style with trailing nulls removed
    vector<string> out; queue<TreeNode*> q; q.push(root);
    while (!q.empty()) {
        TreeNode* t = q.front(); q.pop();
        if (!t) { out.push_back("null"); continue; }
        out.push_back(to_string(t->val)); q.push(t->left); q.push(t->right);
    }
    while (!out.empty() && out.back() == "null") out.pop_back();
    return out;
}
void pre(TreeNode* t, int d, string& s) {
    if (!t) return;
    s += string(d, '-') + to_string(t->val);
    pre(t->left, d + 1, s); pre(t->right, d + 1, s);
}
bool same(TreeNode* a, TreeNode* b) {
    if (!a || !b) return a == b;
    return a->val == b->val && same(a->left, b->left) && same(a->right, b->right);
}
int main() {
    bool ok = true;
    auto chk = [&](string s, vector<string> exp) {
        if (levelOrder(Solution().recoverFromPreorder(s)) != exp) { ok = false; cout << "FAIL 1028 " << s << "\n"; }
    };
    chk("1-2--3--4-5--6--7", {"1","2","5","3","4","6","7"});
    chk("1-2--3---4-5--6---7", {"1","2","5","3","null","6","null","4","null","7"});
    chk("1-401--349---90--88", {"1","401","null","349","88","90"});
    // Round trip: random tree (only-child is always left) -> preorder string -> recover -> same tree.
    mt19937 rng(83);
    for (int it = 0; it < 500; it++) {
        int n = 1 + rng() % 15;
        vector<TreeNode*> nodes{new TreeNode(1 + rng() % 1000000000)};
        while ((int)nodes.size() < n) {
            TreeNode* p = nodes[rng() % nodes.size()];
            if (!p->left) { p->left = new TreeNode(1 + rng() % 1000); nodes.push_back(p->left); }
            else if (!p->right) { p->right = new TreeNode(1 + rng() % 1000); nodes.push_back(p->right); }
        }
        string s; pre(nodes[0], 0, s);
        if (!same(Solution().recoverFromPreorder(s), nodes[0])) { ok = false; cout << "FAIL 1028 " << s << "\n"; }
    }
    cout << (ok ? "OK 1028" : "FAIL 1028") << "\n";
}
