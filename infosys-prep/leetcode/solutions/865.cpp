// LC 865 Smallest Subtree with all the Deepest Nodes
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
    // Returns {height of subtree, root of smallest subtree holding all of this subtree's deepest nodes}.
    pair<int, TreeNode*> dfs(TreeNode* t) {
        if (!t) return {0, nullptr};
        auto L = dfs(t->left), R = dfs(t->right);
        if (L.first > R.first) return {L.first + 1, L.second};   // all deepest nodes are on the left
        if (R.first > L.first) return {R.first + 1, R.second};   // all deepest nodes are on the right
        return {L.first + 1, t};                                  // equal depth on both sides: t joins them
    }
public:
    TreeNode* subtreeWithAllDeepest(TreeNode* root) {
        return dfs(root).second;
    }
};
// ---- tests ----
TreeNode* build(const vector<string>& v) {
    TreeNode* root = new TreeNode(stoi(v[0])); queue<TreeNode*> q; q.push(root); size_t i = 1;
    while (!q.empty() && i < v.size()) {
        TreeNode* t = q.front(); q.pop();
        if (i < v.size() && v[i] != "null") { t->left = new TreeNode(stoi(v[i])); q.push(t->left); } i++;
        if (i < v.size() && v[i] != "null") { t->right = new TreeNode(stoi(v[i])); q.push(t->right); } i++;
    }
    return root;
}
void collect(TreeNode* t, int d, vector<pair<TreeNode*, int>>& all) { if (!t) return; all.push_back({t, d}); collect(t->left, d + 1, all); collect(t->right, d + 1, all); }
int sz(TreeNode* t) { return t ? 1 + sz(t->left) + sz(t->right) : 0; }
bool contains(TreeNode* t, TreeNode* x) { return t && (t == x || contains(t->left, x) || contains(t->right, x)); }
TreeNode* brute(TreeNode* root) {
    vector<pair<TreeNode*, int>> all; collect(root, 0, all);
    int mx = 0; for (auto& p : all) mx = max(mx, p.second);
    TreeNode* best = nullptr;
    for (auto& p : all) {
        bool good = true;
        for (auto& q : all) if (q.second == mx && !contains(p.first, q.first)) good = false;
        if (good && (!best || sz(p.first) < sz(best))) best = p.first;
    }
    return best;
}
int main() {
    bool ok = true;
    auto chk = [&](TreeNode* root, TreeNode* exp) {
        if (Solution().subtreeWithAllDeepest(root) != exp) { ok = false; cout << "FAIL 865\n"; }
    };
    { TreeNode* r = build({"3","5","1","6","2","0","8","null","null","7","4"}); chk(r, r->left->right); }   // node 2
    { TreeNode* r = build({"1"}); chk(r, r); }
    { TreeNode* r = build({"0","1","3","null","2"}); chk(r, r->left->right); }                         // node 2
    mt19937 rng(139);
    for (int it = 0; it < 500; it++) {
        int n = 1 + rng() % 12; vector<TreeNode*> nodes{new TreeNode(0)};
        while ((int)nodes.size() < n) {
            TreeNode* p = nodes[rng() % nodes.size()]; TreeNode*& slot = (rng() % 2) ? p->left : p->right;
            if (!slot) { slot = new TreeNode(nodes.size()); nodes.push_back(slot); }
        }
        chk(nodes[0], brute(nodes[0]));
    }
    cout << (ok ? "OK 865" : "FAIL 865") << "\n";
}
