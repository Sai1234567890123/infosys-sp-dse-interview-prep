// LC 3319 K-th Largest Perfect Subtree Size in Binary Tree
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
    vector<int> sizes;
    // returns the size of the subtree if it is perfect, -1 otherwise (0 for an empty tree)
    int dfs(TreeNode* node) {
        if (!node) return 0;
        int l = dfs(node->left), r = dfs(node->right);
        if (l < 0 || r < 0 || l != r) return -1;   // perfect iff both children perfect with equal size
        int sz = l + r + 1;
        sizes.push_back(sz);
        return sz;
    }
public:
    int kthLargestPerfectSubtree(TreeNode* root, int k) {
        sizes.clear();
        dfs(root);
        if ((int)sizes.size() < k) return -1;
        sort(sizes.rbegin(), sizes.rend());
        return sizes[k - 1];
    }
};
// ---- tests ----
TreeNode* build(const vector<int>& v) {          // level order, -1 = null
    if (v.empty() || v[0] < 0) return nullptr;
    TreeNode* root = new TreeNode(v[0]); queue<TreeNode*> q; q.push(root); size_t i = 1;
    while (!q.empty() && i < v.size()) {
        TreeNode* t = q.front(); q.pop();
        if (i < v.size() && v[i] >= 0) { t->left = new TreeNode(v[i]); q.push(t->left); } i++;
        if (i < v.size() && v[i] >= 0) { t->right = new TreeNode(v[i]); q.push(t->right); } i++;
    }
    return root;
}
int cnt(TreeNode* t) { return t ? 1 + cnt(t->left) + cnt(t->right) : 0; }
int ht(TreeNode* t) { return t ? 1 + max(ht(t->left), ht(t->right)) : 0; }
void collect(TreeNode* t, vector<int>& out) {     // perfect iff nodes == 2^height - 1
    if (!t) return;
    int c = cnt(t), h = ht(t); if (c == (1 << h) - 1) out.push_back(c);
    collect(t->left, out); collect(t->right, out);
}
int main() {
    bool ok = true;
    ok &= Solution().kthLargestPerfectSubtree(build({5,3,6,5,2,5,7,1,8,-1,-1,6,8}), 2) == 3;
    ok &= Solution().kthLargestPerfectSubtree(build({1,2,3,4,5,6,7}), 1) == 7;
    ok &= Solution().kthLargestPerfectSubtree(build({1,2,3,-1,4}), 3) == -1;
    mt19937 rng(31);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 20; vector<int> v(n); for (auto& x : v) x = rng() % 4 ? 1 : -1; v[0] = 1;
        TreeNode* t = build(v); int k = 1 + rng() % 8;
        vector<int> s; collect(t, s); sort(s.rbegin(), s.rend());
        int exp = (int)s.size() >= k ? s[k - 1] : -1;
        if (Solution().kthLargestPerfectSubtree(t, k) != exp) ok = false;
    }
    cout << (ok ? "OK 3319" : "FAIL 3319") << "\n";
}
