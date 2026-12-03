// LC 968 Binary Tree Cameras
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
    int cams = 0;
    // returns 0 = not covered, 1 = covered without a camera, 2 = has a camera
    int dfs(TreeNode* node) {
        if (!node) return 1;                       // null counts as covered, so leaves get no camera
        int l = dfs(node->left), r = dfs(node->right);
        if (l == 0 || r == 0) { cams++; return 2; } // a child needs coverage -> put a camera here
        if (l == 2 || r == 2) return 1;             // a child's camera covers this node
        return 0;                                    // let the parent cover this node
    }
public:
    int minCameraCover(TreeNode* root) {
        if (dfs(root) == 0) cams++;                 // root uncovered: it needs its own camera
        return cams;
    }
};
// ---- tests ----
TreeNode* build(const vector<int>& v) { // level order, -1 = null
    if (v.empty() || v[0] < 0) return nullptr;
    TreeNode* root = new TreeNode(v[0]); queue<TreeNode*> q; q.push(root); size_t i = 1;
    while (!q.empty() && i < v.size()) { TreeNode* c = q.front(); q.pop();
        if (i < v.size() && v[i] >= 0) { c->left = new TreeNode(v[i]); q.push(c->left); } i++;
        if (i < v.size() && v[i] >= 0) { c->right = new TreeNode(v[i]); q.push(c->right); } i++; }
    return root;
}
int brute(vector<int>& par) { // nodes 0..n-1, par[0] = -1; try every camera subset
    int n = par.size(), best = n;
    for (int s = 0; s < (1 << n); s++) { bool good = true;
        for (int u = 0; u < n && good; u++) { bool cov = s >> u & 1; if (par[u] >= 0 && (s >> par[u] & 1)) cov = true;
            for (int v = 0; v < n; v++) if (par[v] == u && (s >> v & 1)) cov = true;
            if (!cov) good = false; }
        if (good) best = min(best, __builtin_popcount(s)); }
    return best;
}
int main() {
    bool ok = true;
    if (Solution().minCameraCover(build({0,0,-1,0,0})) != 1) { ok = false; cout << "FAIL 968 ex1\n"; }
    if (Solution().minCameraCover(build({0,0,-1,0,-1,0,-1,-1,0})) != 2) { ok = false; cout << "FAIL 968 ex2\n"; }
    mt19937 rng(17);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 12 + 1; vector<int> par(n, -1); vector<TreeNode*> nd(n);
        for (int i = 0; i < n; i++) nd[i] = new TreeNode(0);
        for (int i = 1; i < n; i++) while (true) { int p = rng() % i;
            if (!nd[p]->left && rng() % 2) { nd[p]->left = nd[i]; par[i] = p; break; }
            if (!nd[p]->right) { nd[p]->right = nd[i]; par[i] = p; break; } }
        if (Solution().minCameraCover(nd[0]) != brute(par)) { ok = false; cout << "FAIL 968 brute\n"; }
    }
    if (ok) cout << "OK 968\n";
}
