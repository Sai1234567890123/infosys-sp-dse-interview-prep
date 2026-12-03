// LC 701 Insert into a Binary Search Tree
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
    TreeNode* insertIntoBST(TreeNode* root, int val) {
        if (!root) return new TreeNode(val);           // empty tree: new node is the root
        TreeNode* cur = root;
        while (true) {                                 // walk down like a search; attach at the empty spot
            if (val < cur->val) {
                if (!cur->left) { cur->left = new TreeNode(val); break; }
                cur = cur->left;
            } else {
                if (!cur->right) { cur->right = new TreeNode(val); break; }
                cur = cur->right;
            }
        }
        return root;
    }
};
// ---- tests ----
TreeNode* build(const vector<optional<int>>& v) {   // LeetCode level-order format
    if (v.empty() || !v[0]) return nullptr;
    TreeNode* root = new TreeNode(*v[0]); queue<TreeNode*> q; q.push(root); size_t i = 1;
    while (!q.empty() && i < v.size()) {
        TreeNode* t = q.front(); q.pop();
        if (i < v.size() && v[i]) { t->left = new TreeNode(*v[i]); q.push(t->left); } i++;
        if (i < v.size() && v[i]) { t->right = new TreeNode(*v[i]); q.push(t->right); } i++;
    }
    return root;
}
vector<optional<int>> serialize(TreeNode* root) {
    vector<optional<int>> out; queue<TreeNode*> q; q.push(root);
    while (!q.empty()) { TreeNode* t = q.front(); q.pop(); if (!t) { out.push_back(nullopt); continue; } out.push_back(t->val); q.push(t->left); q.push(t->right); }
    while (!out.empty() && !out.back()) out.pop_back();
    return out;
}
bool isBST(TreeNode* t, long long lo, long long hi, vector<int>& vals) {
    if (!t) return true;
    if (t->val <= lo || t->val >= hi) return false;
    bool a = isBST(t->left, lo, t->val, vals); vals.push_back(t->val); return a && isBST(t->right, t->val, hi, vals);
}
int main() {
    bool ok = true;
    using V = vector<optional<int>>;
    ok &= serialize(Solution().insertIntoBST(build({4,2,7,1,3}), 5)) == V({4,2,7,1,3,5});
    ok &= serialize(Solution().insertIntoBST(build({40,20,60,10,30,50,70}), 25)) == V({40,20,60,10,30,50,70,nullopt,nullopt,25});
    ok &= serialize(Solution().insertIntoBST(build({4,2,7,1,3,nullopt,nullopt,nullopt,nullopt,nullopt,nullopt}), 5)) == V({4,2,7,1,3,5});
    mt19937 rng(107);
    for (int it = 0; it < 300 && ok; it++) {
        set<int> s; TreeNode* root = nullptr; int n = rng() % 12;
        for (int i = 0; i < n; i++) { int x = (int)(rng() % 40) - 20; if (!s.count(x)) { s.insert(x); root = Solution().insertIntoBST(root, x); } }
        vector<int> v; if (!isBST(root, LLONG_MIN, LLONG_MAX, v) || v != vector<int>(s.begin(), s.end())) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 701" : "FAIL 701") << "\n";
}
