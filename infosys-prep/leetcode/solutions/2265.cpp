// LC 2265 Count Nodes Equal to Average of Subtree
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
    int res = 0;
    // returns {sum, count} of the subtree rooted at t (post-order)
    pair<int,int> dfs(TreeNode* t) {
        if (!t) return {0, 0};
        auto [ls, lc] = dfs(t->left);
        auto [rs, rc] = dfs(t->right);
        int s = ls + rs + t->val, c = lc + rc + 1;
        if (s / c == t->val) res++;          // average rounded down
        return {s, c};
    }
public:
    int averageOfSubtree(TreeNode* root) {
        res = 0;
        dfs(root);
        return res;
    }
};
// ---- tests ----
const int NUL = INT_MIN;
TreeNode* build(const vector<int>& a) {
    if (a.empty() || a[0] == NUL) return nullptr;
    TreeNode* root = new TreeNode(a[0]); queue<TreeNode*> q; q.push(root); size_t i = 1;
    while (!q.empty() && i < a.size()) {
        TreeNode* u = q.front(); q.pop();
        if (i < a.size() && a[i] != NUL) { u->left = new TreeNode(a[i]); q.push(u->left); } i++;
        if (i < a.size() && a[i] != NUL) { u->right = new TreeNode(a[i]); q.push(u->right); } i++;
    }
    return root;
}
void collect(TreeNode* t, vector<int>& v) { if (!t) return; v.push_back(t->val); collect(t->left, v); collect(t->right, v); }
int brute(TreeNode* t) {
    if (!t) return 0;
    vector<int> v; collect(t, v); int s = accumulate(v.begin(), v.end(), 0);
    return (s / (int)v.size() == t->val) + brute(t->left) + brute(t->right);
}
int main() {
    Solution sol; bool ok = true;
    ok &= sol.averageOfSubtree(build({4,8,5,0,1,NUL,6})) == 5;
    ok &= sol.averageOfSubtree(build({1})) == 1;
    mt19937 rng(137);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 12 + 1; vector<int> a(n); for (int& x : a) x = (rng() % 4 == 0) ? NUL : int(rng() % 6);
        a[0] = rng() % 6;
        TreeNode* r = build(a);
        if (sol.averageOfSubtree(r) != brute(r)) ok = false;
    }
    puts(ok ? "OK 2265" : "FAIL 2265");
}
