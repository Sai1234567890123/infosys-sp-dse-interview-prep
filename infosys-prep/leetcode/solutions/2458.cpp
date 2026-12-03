// LC 2458 Height of Binary Tree After Subtree Removal Queries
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
    vector<int> tin, tout, depthAt;   // entry/exit time per value, depth of node visited at time t
    int timer = 0;
    void dfs(TreeNode* node, int d) {
        if (!node) return;
        tin[node->val] = timer;
        depthAt[timer++] = d;
        dfs(node->left, d + 1);
        dfs(node->right, d + 1);
        tout[node->val] = timer - 1;  // subtree occupies times tin..tout (contiguous)
    }
public:
    vector<int> treeQueries(TreeNode* root, vector<int>& queries) {
        const int N = 100001;
        tin.assign(N, 0); tout.assign(N, 0); depthAt.assign(N, 0); timer = 0;
        dfs(root, 0);
        int n = timer;
        // pre[t] = max depth among times < t, suf[t] = max depth among times >= t
        vector<int> pre(n + 1, 0), suf(n + 2, 0);
        for (int t = 0; t < n; t++) pre[t + 1] = max(pre[t], depthAt[t]);
        for (int t = n - 1; t >= 0; t--) suf[t] = max(suf[t + 1], depthAt[t]);
        vector<int> ans;
        for (int q : queries)   // remaining nodes = times outside [tin, tout]
            ans.push_back(max(pre[tin[q]], suf[tout[q] + 1]));
        return ans;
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
int heightSkip(TreeNode* n, int skip, int d) {
    if (!n || n->val == skip) return -1;
    return max({d, heightSkip(n->left, skip, d + 1), heightSkip(n->right, skip, d + 1)});
}
int main() {
    bool ok = true;
    auto chk = [&](TreeNode* r, vector<int> q, vector<int> exp) { auto g = Solution().treeQueries(r, q); if (g != exp) { ok = false; cout << "mismatch\n"; } };
    chk(build({1,3,4,2,NUL,6,5,NUL,NUL,NUL,NUL,NUL,7}), {4}, {2});
    chk(build({5,8,9,2,1,3,7,4,6}), {3,2,4,8}, {3,2,3,2});
    mt19937 rng(23);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 2 + rng() % 12;
        vector<int> perm(n); iota(perm.begin(), perm.end(), 1); shuffle(perm.begin(), perm.end(), rng);
        vector<TreeNode*> nodes; for (int v : perm) nodes.push_back(new TreeNode(v));
        for (int i = 1; i < n; i++) {   // attach node i to a random earlier node with a free slot
            while (true) {
                TreeNode* p = nodes[rng() % i];
                if (rng() % 2) { if (!p->left) { p->left = nodes[i]; break; } }
                else { if (!p->right) { p->right = nodes[i]; break; } }
            }
        }
        vector<int> q, exp;
        for (int i = 1; i < n; i++) { q.push_back(nodes[i]->val); exp.push_back(heightSkip(nodes[0], nodes[i]->val, 0)); }
        chk(nodes[0], q, exp);
    }
    cout << (ok ? "OK 2458" : "FAIL 2458") << "\n";
}
