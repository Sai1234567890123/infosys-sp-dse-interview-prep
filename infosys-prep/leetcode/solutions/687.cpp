// LC 687 Longest Univalue Path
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
    int longestUnivaluePath(TreeNode* root) {
        int best = 0;
        arm(root, best);
        return best;
    }
private:
    // returns the longest downward same-value path (in edges) starting at t
    int arm(TreeNode* t, int& best) {
        if (!t) return 0;
        int l = arm(t->left, best), r = arm(t->right, best);
        int L = (t->left && t->left->val == t->val) ? l + 1 : 0;    // extend only through equal child
        int R = (t->right && t->right->val == t->val) ? r + 1 : 0;
        best = max(best, L + R);   // path that bends at t
        return max(L, R);          // parent can only continue one side
    }
};
// ---- tests ----
const int NUL = INT_MIN;
TreeNode* build(vector<int> v) {   // LeetCode level-order format, NUL = null
    if (v.empty() || v[0] == NUL) return nullptr;
    TreeNode* root = new TreeNode(v[0]); queue<TreeNode*> q; q.push(root); size_t i = 1;
    while (!q.empty() && i < v.size()) { TreeNode* u = q.front(); q.pop();
        if (i < v.size() && v[i] != NUL) { u->left = new TreeNode(v[i]); q.push(u->left); } i++;
        if (i < v.size() && v[i] != NUL) { u->right = new TreeNode(v[i]); q.push(u->right); } i++; }
    return root;
}
vector<int> ser(TreeNode* root) {   // back to level-order, trailing nulls removed
    vector<int> r; queue<TreeNode*> q; q.push(root);
    while (!q.empty()) { TreeNode* u = q.front(); q.pop(); if (!u) { r.push_back(NUL); continue; } r.push_back(u->val); q.push(u->left); q.push(u->right); }
    while (!r.empty() && r.back() == NUL) r.pop_back();
    return r;
}
TreeNode* randTree(mt19937& rng, int n, int lo, int hi) {   // random shape, values in [lo,hi]
    if (n == 0) return nullptr;
    int L = rng() % n; TreeNode* t = new TreeNode(lo + (int)(rng() % (hi - lo + 1)));
    t->left = randTree(rng, L, lo, hi); t->right = randTree(rng, n - 1 - L, lo, hi); return t;
}
int main() {
    bool ok = true;
    auto chk = [&](TreeNode* t, int exp) { int r = Solution().longestUnivaluePath(t); if (r != exp) { ok = false; printf("FAIL 687 got %d exp %d\n", r, exp); } };
    chk(build({5,4,5,1,1,NUL,5}), 2); chk(build({1,4,5,4,4,NUL,5}), 2); chk(nullptr, 0);
    mt19937 rng(11);
    for (int t = 0; t < 400; t++) {
        TreeNode* r = randTree(rng, rng() % 12, 0, 2);
        // brute: build adjacency of same-valued edges, BFS from every node
        vector<TreeNode*> nodes; function<void(TreeNode*)> c = [&](TreeNode* u) { if (!u) return; nodes.push_back(u); c(u->left); c(u->right); }; c(r);
        map<TreeNode*, vector<TreeNode*>> adj;
        for (auto u : nodes) for (auto ch : {u->left, u->right}) if (ch && ch->val == u->val) { adj[u].push_back(ch); adj[ch].push_back(u); }
        int b = 0;
        for (auto s : nodes) { map<TreeNode*, int> dist; queue<TreeNode*> q; q.push(s); dist[s] = 0;
            while (!q.empty()) { auto u = q.front(); q.pop(); b = max(b, dist[u]); for (auto v : adj[u]) if (!dist.count(v)) { dist[v] = dist[u] + 1; q.push(v); } } }
        chk(r, b);
    }
    if (ok) puts("OK 687");
}
