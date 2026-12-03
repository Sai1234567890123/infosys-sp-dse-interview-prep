// LC 1530 Number of Good Leaf Nodes Pairs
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
    int D, pairs = 0;
    // returns cnt[d] = number of leaves at distance d below node (only d <= D matters)
    vector<int> dfs(TreeNode* node) {
        vector<int> cnt(D + 1, 0);
        if (!node) return cnt;
        if (!node->left && !node->right) { cnt[0] = 1; return cnt; }
        vector<int> L = dfs(node->left), R = dfs(node->right);
        // pairs whose path turns at this node: depth i on the left, j on the right
        for (int i = 0; i <= D; i++)
            for (int j = 0; i + j + 2 <= D; j++)
                pairs += L[i] * R[j];
        for (int d = 0; d < D; d++) cnt[d + 1] = L[d] + R[d];   // one edge further from the parent
        return cnt;
    }
public:
    int countPairs(TreeNode* root, int distance) {
        D = distance; pairs = 0;
        dfs(root);
        return pairs;
    }
};
// ---- tests ----
const int NUL = INT_MIN;
TreeNode* build(const vector<int>& v) {          // LeetCode level-order, NUL = null
    if (v.empty() || v[0] == NUL) return nullptr;
    TreeNode* root = new TreeNode(v[0]); queue<TreeNode*> q; q.push(root); size_t i = 1;
    while (!q.empty() && i < v.size()) {
        TreeNode* t = q.front(); q.pop();
        if (i < v.size() && v[i] != NUL) { t->left = new TreeNode(v[i]); q.push(t->left); } i++;
        if (i < v.size() && v[i] != NUL) { t->right = new TreeNode(v[i]); q.push(t->right); } i++;
    }
    return root;
}
vector<TreeNode*> randomTree(int n, mt19937& rng) {   // random shape, nodes[0] is root
    vector<TreeNode*> nodes{new TreeNode(0)};
    while ((int)nodes.size() < n) {
        TreeNode* p = nodes[rng() % nodes.size()];
        TreeNode* c = new TreeNode(0);
        if (rng() % 2) { if (!p->left) { p->left = c; nodes.push_back(c); } else delete c; }
        else { if (!p->right) { p->right = c; nodes.push_back(c); } else delete c; }
    }
    return nodes;
}
int brute(vector<TreeNode*>& nodes, int dist) {
    int n = nodes.size(); map<TreeNode*, int> id; for (int i = 0; i < n; i++) id[nodes[i]] = i;
    vector<vector<int>> g(n);
    for (int i = 0; i < n; i++) for (TreeNode* c : {nodes[i]->left, nodes[i]->right}) if (c) { g[i].push_back(id[c]); g[id[c]].push_back(i); }
    vector<int> leaves; for (int i = 0; i < n; i++) if (!nodes[i]->left && !nodes[i]->right) leaves.push_back(i);
    int c = 0;
    for (int s : leaves) {
        vector<int> d(n, -1); queue<int> q; d[s] = 0; q.push(s);
        while (!q.empty()) { int u = q.front(); q.pop(); for (int v : g[u]) if (d[v] < 0) { d[v] = d[u] + 1; q.push(v); } }
        for (int t : leaves) if (t > s && d[t] <= dist) c++;
    }
    return c;
}
int main() {
    bool ok = true;
    ok &= Solution().countPairs(build({1,2,3,NUL,4}), 3) == 1;
    ok &= Solution().countPairs(build({1,2,3,4,5,6,7}), 3) == 2;
    ok &= Solution().countPairs(build({7,1,4,6,NUL,5,3,NUL,NUL,NUL,NUL,NUL,2}), 3) == 1;
    mt19937 rng(43);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 30, dist = 1 + rng() % 10; auto nodes = randomTree(n, rng);
        if (Solution().countPairs(nodes[0], dist) != brute(nodes, dist)) { ok = false; cout << "FAIL 1530 case\n"; }
    }
    cout << (ok ? "OK 1530" : "FAIL 1530") << "\n";
}
