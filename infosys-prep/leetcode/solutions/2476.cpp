// LC 2476 Closest Nodes Queries in a Binary Search Tree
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
    vector<vector<int>> closestNodes(TreeNode* root, vector<int>& queries) {
        // the tree may be unbalanced (height up to 1e5), so flatten it into a sorted array first
        vector<int> vals;
        stack<TreeNode*> st; TreeNode* cur = root;
        while (cur || !st.empty()) {                 // iterative in-order traversal = sorted order
            while (cur) { st.push(cur); cur = cur->left; }
            cur = st.top(); st.pop();
            vals.push_back(cur->val);
            cur = cur->right;
        }
        vector<vector<int>> ans;
        for (int q : queries) {
            auto it = lower_bound(vals.begin(), vals.end(), q);       // first value >= q
            int mx = it == vals.end() ? -1 : *it;
            int mn;
            if (it != vals.end() && *it == q) mn = q;                 // exact match
            else mn = it == vals.begin() ? -1 : *prev(it);            // largest value < q
            ans.push_back({mn, mx});
        }
        return ans;
    }
};
// ---- tests ----
TreeNode* build(const vector<int>& a) {   // LeetCode level order, -1 = null
    if (a.empty() || a[0] == -1) return nullptr;
    TreeNode* root = new TreeNode(a[0]); queue<TreeNode*> q; q.push(root); size_t i = 1;
    while (!q.empty() && i < a.size()) {
        TreeNode* t = q.front(); q.pop();
        if (i < a.size() && a[i] != -1) { t->left = new TreeNode(a[i]); q.push(t->left); } i++;
        if (i < a.size() && a[i] != -1) { t->right = new TreeNode(a[i]); q.push(t->right); } i++;
    }
    return root;
}
int main() {
    bool ok = true;
    const int N = -1;
    { TreeNode* r = build({6,2,13,1,4,9,15,N,N,N,N,N,N,14}); vector<int> q{2,5,16}; ok &= Solution().closestNodes(r, q) == vector<vector<int>>{{2,2},{4,6},{15,-1}}; }
    { TreeNode* r = build({4,N,9}); vector<int> q{3}; ok &= Solution().closestNodes(r, q) == vector<vector<int>>{{-1,4}}; }
    if (!ok) { cout << "FAIL 2476 examples\n"; return 0; }
    mt19937 rng(167);
    for (int it = 0; it < 400; it++) {
        int n = 2 + rng() % 10; set<int> s; while ((int)s.size() < n) s.insert(1 + rng() % 30);
        vector<int> v(s.begin(), s.end()); shuffle(v.begin(), v.end(), rng);
        TreeNode* root = nullptr;   // BST by insertion
        for (int x : v) { TreeNode** c = &root; while (*c) c = x < (*c)->val ? &(*c)->left : &(*c)->right; *c = new TreeNode(x); }
        vector<int> q(5); for (auto& x : q) x = 1 + rng() % 32;
        vector<vector<int>> want;
        for (int x : q) { int mn = -1, mx = -1; for (int y : v) { if (y <= x) mn = max(mn, y); if (y >= x && (mx == -1 || y < mx)) mx = y; } want.push_back({mn, mx}); }
        if (Solution().closestNodes(root, q) != want) { ok = false; break; }
    }
    cout << (ok ? "OK 2476" : "FAIL 2476 brute") << "\n";
}
