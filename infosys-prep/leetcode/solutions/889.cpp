// LC 889 Construct Binary Tree from Preorder and Postorder Traversal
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
    unordered_map<int, int> postIdx;                   // value -> index in postorder
    vector<int> pre;
    // build the subtree whose preorder is pre[pl..pr] and postorder starts at post[ql]
    TreeNode* build(int pl, int pr, int ql) {
        if (pl > pr) return nullptr;
        TreeNode* root = new TreeNode(pre[pl]);
        if (pl == pr) return root;
        // pre[pl+1] is the root of the left subtree (we choose left when ambiguous);
        // in postorder it is the last node of that subtree, which gives its size
        int leftSize = postIdx[pre[pl + 1]] - ql + 1;
        root->left = build(pl + 1, pl + leftSize, ql);
        root->right = build(pl + leftSize + 1, pr, ql + leftSize);
        return root;
    }
public:
    TreeNode* constructFromPrePost(vector<int>& preorder, vector<int>& postorder) {
        pre = preorder;
        for (int i = 0; i < (int)postorder.size(); i++) postIdx[postorder[i]] = i;
        return build(0, (int)preorder.size() - 1, 0);
    }
};
// ---- tests ----
void preT(TreeNode* t, vector<int>& o) { if (!t) return; o.push_back(t->val); preT(t->left, o); preT(t->right, o); }
void postT(TreeNode* t, vector<int>& o) { if (!t) return; postT(t->left, o); postT(t->right, o); o.push_back(t->val); }
bool valid(vector<int> pre, vector<int> post) {
    TreeNode* r = Solution().constructFromPrePost(pre, post);
    vector<int> a, b; preT(r, a); postT(r, b);
    return a == pre && b == post;
}
int main() {
    bool ok = true;
    ok &= valid({1,2,4,5,3,6,7}, {4,5,2,6,7,3,1});
    ok &= valid({1}, {1});
    mt19937 rng(97);
    for (int it = 0; it < 300 && ok; it++) {                 // random trees with values 1..n
        int n = 1 + rng() % 12; vector<int> vals(n); iota(vals.begin(), vals.end(), 1); shuffle(vals.begin(), vals.end(), rng);
        vector<TreeNode*> nodes{new TreeNode(vals[0])};
        for (int i = 1; i < n; i++) {
            while (true) {
                TreeNode* p = nodes[rng() % nodes.size()];
                if (rng() % 2 && !p->left) { p->left = new TreeNode(vals[i]); nodes.push_back(p->left); break; }
                if (!p->right) { p->right = new TreeNode(vals[i]); nodes.push_back(p->right); break; }
            }
        }
        vector<int> a, b; preT(nodes[0], a); postT(nodes[0], b);
        if (!valid(a, b)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 889" : "FAIL 889") << "\n";
}
