// LC 2641 Cousins in Binary Tree II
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
    TreeNode* replaceValueInTree(TreeNode* root) {
        root->val = 0;                              // the root has no cousins
        vector<TreeNode*> level{root};
        while (!level.empty()) {
            long long nextSum = 0;                  // sum of ORIGINAL values on the next level
            for (TreeNode* u : level) {
                if (u->left) nextSum += u->left->val;
                if (u->right) nextSum += u->right->val;
            }
            vector<TreeNode*> next;
            for (TreeNode* u : level) {
                long long sib = (u->left ? u->left->val : 0) + (u->right ? u->right->val : 0);
                // cousins = everyone on the next level except this parent's own children
                if (u->left) { u->left->val = nextSum - sib; next.push_back(u->left); }
                if (u->right) { u->right->val = nextSum - sib; next.push_back(u->right); }
            }
            level = next;
        }
        return root;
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
vector<int> serialize(TreeNode* r) {
    vector<int> out; queue<TreeNode*> q; q.push(r);
    while (!q.empty()) { TreeNode* u = q.front(); q.pop(); if (!u) { out.push_back(NUL); continue; } out.push_back(u->val); q.push(u->left); q.push(u->right); }
    while (!out.empty() && out.back() == NUL) out.pop_back();
    return out;
}
int main() {
    bool ok = true;
    ok &= serialize(Solution().replaceValueInTree(build({5,4,9,1,10,NUL,7}))) == vector<int>{0,0,0,7,7,NUL,11};
    ok &= serialize(Solution().replaceValueInTree(build({3,1,2}))) == vector<int>{0,0,0};
    mt19937 rng(31);
    for (int it = 0; it < 300 && ok; it++) {        // brute: compare every pair of nodes by depth and parent
        int n = 1 + rng() % 12; vector<TreeNode*> nd; vector<int> par(n, -1), dep(n, 0), orig(n);
        for (int i = 0; i < n; i++) { orig[i] = 1 + rng() % 20; nd.push_back(new TreeNode(orig[i])); }
        for (int v = 1; v < n; v++) while (true) { int u = rng() % v; TreeNode*& s = (rng() % 2) ? nd[u]->left : nd[u]->right;
            if (!s) { s = nd[v]; par[v] = u; dep[v] = dep[u] + 1; break; } }
        Solution().replaceValueInTree(nd[0]);
        for (int i = 0; i < n; i++) { int e = 0; for (int j = 0; j < n; j++) if (dep[j] == dep[i] && par[j] != par[i]) e += orig[j];
            if (nd[i]->val != e) ok = false; }
    }
    cout << (ok ? "OK 2641" : "FAIL 2641") << "\n";
}
