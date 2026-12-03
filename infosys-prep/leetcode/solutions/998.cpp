// LC 998 Maximum Binary Tree II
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
    TreeNode* insertIntoMaxTree(TreeNode* root, int val) {
        // val is appended at the END of the list, so it can only go down the right spine
        if (root == nullptr || val > root->val)
            return new TreeNode(val, root, nullptr);   // new max: old tree becomes its left part
        root->right = insertIntoMaxTree(root->right, val);
        return root;
    }
};
// ---- tests ----
const int NUL = INT_MIN;
TreeNode* build(const vector<int>& v) {
    if (v.empty() || v[0] == NUL) return nullptr;
    TreeNode* root = new TreeNode(v[0]); queue<TreeNode*> q; q.push(root); size_t i = 1;
    while (!q.empty() && i < v.size()) {
        TreeNode* c = q.front(); q.pop();
        if (i < v.size() && v[i] != NUL) { c->left = new TreeNode(v[i]); q.push(c->left); } i++;
        if (i < v.size() && v[i] != NUL) { c->right = new TreeNode(v[i]); q.push(c->right); } i++;
    }
    return root;
}
vector<int> ser(TreeNode* root) {
    vector<int> out; queue<TreeNode*> q; q.push(root);
    while (!q.empty()) { TreeNode* c = q.front(); q.pop(); if (!c) { out.push_back(NUL); continue; } out.push_back(c->val); q.push(c->left); q.push(c->right); }
    while (!out.empty() && out.back() == NUL) out.pop_back();
    return out;
}
TreeNode* construct(const vector<int>& a, int l, int r) {
    if (l > r) return nullptr;
    int m = l; for (int i = l; i <= r; i++) if (a[i] > a[m]) m = i;
    return new TreeNode(a[m], construct(a, l, m - 1), construct(a, m + 1, r));
}
int main() {
    bool ok = true;
    ok &= ser(Solution().insertIntoMaxTree(build({4,1,3,NUL,NUL,2}), 5)) == vector<int>({5,4,NUL,1,3,NUL,NUL,2});
    ok &= ser(Solution().insertIntoMaxTree(build({5,2,4,NUL,1}), 3)) == vector<int>({5,2,4,NUL,1,NUL,3});
    ok &= ser(Solution().insertIntoMaxTree(build({5,2,3,NUL,1}), 4)) == vector<int>({5,2,4,NUL,1,3});
    mt19937 rng(2);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 1 + rng() % 10; vector<int> p(100); iota(p.begin(), p.end(), 1); shuffle(p.begin(), p.end(), rng);
        vector<int> a(p.begin(), p.begin() + n); int val = p[n];
        vector<int> b = a; b.push_back(val);
        if (ser(Solution().insertIntoMaxTree(construct(a, 0, n - 1), val)) != ser(construct(b, 0, n))) ok = false;
    }
    cout << (ok ? "OK 998" : "FAIL 998") << "\n";
}
