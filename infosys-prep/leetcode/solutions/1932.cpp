// LC 1932 Merge BSTs to Create Single BST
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
    unordered_map<int, TreeNode*> roots;             // root value -> tree not merged yet
    // Check BST bounds (lo, hi) while plugging matching trees into leaves.
    bool build(TreeNode* node, int lo, int hi) {
        if (!node) return true;
        if (node->val <= lo || node->val >= hi) return false;
        if (!node->left && !node->right) {
            auto it = roots.find(node->val);
            if (it != roots.end()) {                  // replace this leaf by the tree with the same root value
                node->left = it->second->left;
                node->right = it->second->right;
                roots.erase(it);
            }
        }
        return build(node->left, lo, node->val) && build(node->right, node->val, hi);
    }
public:
    TreeNode* canMerge(vector<TreeNode*>& trees) {
        unordered_set<int> leaves;
        for (auto t : trees) {
            roots[t->val] = t;
            if (t->left) leaves.insert(t->left->val);
            if (t->right) leaves.insert(t->right->val);
        }
        TreeNode* top = nullptr;                      // final root: its value is nobody's leaf
        for (auto t : trees)
            if (!leaves.count(t->val)) { top = t; break; }
        if (!top) return nullptr;
        roots.erase(top->val);
        bool ok = build(top, INT_MIN, INT_MAX);
        return (ok && roots.empty()) ? top : nullptr; // every tree must have been used
    }
};
// ---- tests ----
TreeNode* fromLevel(vector<int> v) {                  // -1 = null
    if (v.empty()) return nullptr;
    TreeNode* r = new TreeNode(v[0]); queue<TreeNode*> q; q.push(r); size_t i = 1;
    while (!q.empty() && i < v.size()) {
        TreeNode* c = q.front(); q.pop();
        if (i < v.size() && v[i] != -1) { c->left = new TreeNode(v[i]); q.push(c->left); } i++;
        if (i < v.size() && v[i] != -1) { c->right = new TreeNode(v[i]); q.push(c->right); } i++;
    }
    return r;
}
vector<int> toLevel(TreeNode* r) {
    vector<int> out; if (!r) return out;
    queue<TreeNode*> q; q.push(r);
    while (!q.empty()) { TreeNode* c = q.front(); q.pop(); if (!c) { out.push_back(-1); continue; } out.push_back(c->val); q.push(c->left); q.push(c->right); }
    while (!out.empty() && out.back() == -1) out.pop_back();
    return out;
}
TreeNode* clone(TreeNode* t) { return t ? new TreeNode(t->val, clone(t->left), clone(t->right)) : nullptr; }
bool isBST(TreeNode* t, long lo, long hi) { return !t || (t->val > lo && t->val < hi && isBST(t->left, lo, t->val) && isBST(t->right, t->val, hi)); }
void leavesOf(TreeNode* t, vector<TreeNode*>& out) { if (!t) return; if (!t->left && !t->right) out.push_back(t); leavesOf(t->left, out); leavesOf(t->right, out); }
// brute: try every sequence of operations
bool bruteRec(vector<TreeNode*> ts, vector<int>& res) {
    if (ts.size() == 1) { if (isBST(ts[0], LONG_MIN, LONG_MAX)) { res = toLevel(ts[0]); return true; } return false; }
    for (size_t i = 0; i < ts.size(); i++) for (size_t j = 0; j < ts.size(); j++) if (i != j) {
        vector<TreeNode*> lv; leavesOf(ts[i], lv);
        for (size_t k = 0; k < lv.size(); k++) if (lv[k]->val == ts[j]->val) {
            vector<TreeNode*> c; for (auto t : ts) c.push_back(clone(t));
            vector<TreeNode*> lv2; leavesOf(c[i], lv2);
            lv2[k]->left = c[j]->left; lv2[k]->right = c[j]->right;
            c.erase(c.begin() + j);
            if (bruteRec(c, res)) return true;
        }
    }
    return false;
}
int main() {
    bool good = true;
    auto check = [&](vector<vector<int>> in, vector<int> exp) {
        vector<TreeNode*> ts; for (auto& v : in) ts.push_back(fromLevel(v));
        auto got = toLevel(Solution().canMerge(ts));
        if (got != exp) { good = false; printf("FAIL 1932\n"); }
    };
    check({{2,1},{3,2,5},{5,4}}, {3,2,5,1,-1,4});
    check({{5,3,8},{3,2,6}}, {});
    check({{5,4},{3}}, {});
    mt19937 rng(48);
    int positives = 0;
    for (int t = 0; t < 400 && good; t++) {
        int n = 1 + rng() % 4;
        vector<vector<int>> in; set<int> rootVals;
        while ((int)in.size() < n) {
            int r = 1 + rng() % 9; if (rootVals.count(r)) continue;
            vector<int> v = {r};
            int sh = rng() % 4;
            int L = (sh & 1) && r > 1 ? 1 + rng() % (r - 1) : -1;
            int R = (sh & 2) && r < 9 ? r + 1 + rng() % (9 - r) : -1;
            if (L != -1 || R != -1) { v.push_back(L); v.push_back(R); }
            while (!v.empty() && v.back() == -1) v.pop_back();
            rootVals.insert(r); in.push_back(v);
        }
        vector<TreeNode*> ts; for (auto& v : in) ts.push_back(fromLevel(v));
        vector<int> exp; if (!bruteRec(ts, exp)) exp.clear();
        check(in, exp);
        positives += !exp.empty();
    }
    if (positives < 20) { good = false; printf("FAIL 1932 too few positive cases %d\n", positives); }
    if (good) puts("OK 1932");
}
