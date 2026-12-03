// LC 1305 All Elements in Two Binary Search Trees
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
    void inorder(TreeNode* node, vector<int>& out) {   // in-order of a BST is sorted
        if (!node) return;
        inorder(node->left, out);
        out.push_back(node->val);
        inorder(node->right, out);
    }
public:
    vector<int> getAllElements(TreeNode* root1, TreeNode* root2) {
        vector<int> a, b, res;
        inorder(root1, a);
        inorder(root2, b);
        // merge two sorted lists, like in merge sort
        size_t i = 0, j = 0;
        while (i < a.size() || j < b.size()) {
            if (j == b.size() || (i < a.size() && a[i] <= b[j])) res.push_back(a[i++]);
            else res.push_back(b[j++]);
        }
        return res;
    }
};
// ---- tests ----
const int NUL = INT_MIN;
TreeNode* build(const vector<int>& v) {   // LeetCode level-order format
    if (v.empty() || v[0] == NUL) return nullptr;
    TreeNode* root = new TreeNode(v[0]); queue<TreeNode*> q; q.push(root); size_t i = 1;
    while (!q.empty() && i < v.size()) {
        TreeNode* t = q.front(); q.pop();
        if (i < v.size() && v[i] != NUL) { t->left = new TreeNode(v[i]); q.push(t->left); } i++;
        if (i < v.size() && v[i] != NUL) { t->right = new TreeNode(v[i]); q.push(t->right); } i++;
    }
    return root;
}
TreeNode* insert(TreeNode* r, int x) { if (!r) return new TreeNode(x); if (x < r->val) r->left = insert(r->left, x); else r->right = insert(r->right, x); return r; }
int main() {
    bool ok = true;
    if (Solution().getAllElements(build({2,1,4}), build({1,0,3})) != vector<int>{0,1,1,2,3,4}) { ok = false; printf("FAIL 1305 ex1\n"); }
    if (Solution().getAllElements(build({1,NUL,8}), build({8,1})) != vector<int>{1,1,8,8}) { ok = false; printf("FAIL 1305 ex2\n"); }
    mt19937 rng(19);
    for (int it = 0; it < 300; it++) {
        TreeNode *r1 = nullptr, *r2 = nullptr; vector<int> all;
        int n1 = rng()%8, n2 = rng()%8;
        for (int i = 0; i < n1; i++) { int x = (int)(rng()%21)-10; r1 = insert(r1, x); all.push_back(x); }
        for (int i = 0; i < n2; i++) { int x = (int)(rng()%21)-10; r2 = insert(r2, x); all.push_back(x); }
        sort(all.begin(), all.end());
        if (Solution().getAllElements(r1, r2) != all) { ok = false; printf("FAIL 1305 brute\n"); break; }
    }
    if (ok) printf("OK 1305\n");
}
