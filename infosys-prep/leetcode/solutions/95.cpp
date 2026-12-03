// LC 95 Unique Binary Search Trees II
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
    // all BSTs that use exactly the values lo..hi
    vector<TreeNode*> gen(int lo, int hi) {
        if (lo > hi) return {nullptr};                   // one way to build an empty tree
        vector<TreeNode*> res;
        for (int root = lo; root <= hi; root++) {        // pick the root; smaller values go left, larger right
            vector<TreeNode*> L = gen(lo, root - 1), R = gen(root + 1, hi);
            for (TreeNode* l : L)
                for (TreeNode* r : R) res.push_back(new TreeNode(root, l, r));   // subtrees may be shared
        }
        return res;
    }
public:
    vector<TreeNode*> generateTrees(int n) {
        return gen(1, n);
    }
};
// ---- tests ----
string ser(TreeNode* root) {   // level order with "null", trailing nulls trimmed
    vector<string> out; queue<TreeNode*> q; q.push(root);
    while (!q.empty()) { TreeNode* c = q.front(); q.pop(); if (!c) { out.push_back("null"); continue; } out.push_back(to_string(c->val)); q.push(c->left); q.push(c->right); }
    while (!out.empty() && out.back() == "null") out.pop_back();
    string s = "["; for (size_t i = 0; i < out.size(); i++) s += (i ? "," : "") + out[i]; return s + "]";
}
TreeNode* insert(TreeNode* r, int v) { if (!r) return new TreeNode(v); if (v < r->val) r->left = insert(r->left, v); else r->right = insert(r->right, v); return r; }
int main() {
    bool ok = true;
    {
        set<string> got; for (auto t : Solution().generateTrees(3)) got.insert(ser(t));
        set<string> want{"[1,null,2,null,3]","[1,null,3,2]","[2,1,3]","[3,1,null,null,2]","[3,2,null,1]"};
        ok &= got == want && Solution().generateTrees(3).size() == 5;
    }
    { auto v = Solution().generateTrees(1); ok &= v.size() == 1 && ser(v[0]) == "[1]"; }
    for (int n = 1; n <= 7 && ok; n++) {   // brute: insert every permutation into a BST, collect the shapes
        vector<int> p(n); iota(p.begin(), p.end(), 1); set<string> want;
        do { TreeNode* r = nullptr; for (int v : p) r = insert(r, v); want.insert(ser(r)); } while (next_permutation(p.begin(), p.end()));
        auto v = Solution().generateTrees(n); set<string> got; for (auto t : v) got.insert(ser(t));
        ok &= got == want && v.size() == want.size();
    }
    cout << (ok ? "OK 95" : "FAIL 95") << "\n";
}
