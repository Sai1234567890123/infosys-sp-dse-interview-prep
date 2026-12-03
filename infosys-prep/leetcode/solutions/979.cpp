// LC 979 Distribute Coins in Binary Tree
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
    int moves = 0;
    // returns the coin surplus of this subtree (coins - nodes); negative means it needs coins
    int excess(TreeNode* node) {
        if (!node) return 0;
        int L = excess(node->left), R = excess(node->right);
        moves += abs(L) + abs(R);          // every surplus/deficit coin crosses the child edge once
        return node->val + L + R - 1;      // keep one coin here, pass the rest up (or ask for coins)
    }
public:
    int distributeCoins(TreeNode* root) {
        moves = 0;
        excess(root);
        return moves;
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
int brute(vector<TreeNode*>& nodes) {    // BFS over coin distributions
    int n = nodes.size(); map<TreeNode*, int> id; for (int i = 0; i < n; i++) id[nodes[i]] = i;
    vector<pair<int,int>> edges;
    for (int i = 0; i < n; i++) {
        if (nodes[i]->left) edges.push_back({i, id[nodes[i]->left]});
        if (nodes[i]->right) edges.push_back({i, id[nodes[i]->right]});
    }
    vector<int> s(n); for (int i = 0; i < n; i++) s[i] = nodes[i]->val;
    vector<int> goal(n, 1);
    map<vector<int>, int> d; queue<vector<int>> q; d[s] = 0; q.push(s);
    while (!q.empty()) {
        auto v = q.front(); q.pop(); if (v == goal) return d[v];
        for (auto [a, b] : edges) for (int dir = 0; dir < 2; dir++) {
            int from = dir ? a : b, to = dir ? b : a;
            if (v[from] == 0) continue;
            auto w = v; w[from]--; w[to]++;
            if (!d.count(w)) { d[w] = d[v] + 1; q.push(w); }
        }
    }
    return -1;
}
int main() {
    bool ok = true;
    ok &= Solution().distributeCoins(build({3,0,0})) == 2;
    ok &= Solution().distributeCoins(build({0,3,0})) == 3;
    mt19937 rng(37);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 1 + rng() % 6; auto nodes = randomTree(n, rng);
        for (int c = 0; c < n; c++) nodes[rng() % n]->val++;
        if (Solution().distributeCoins(nodes[0]) != brute(nodes)) { ok = false; cout << "FAIL 979 case\n"; }
    }
    cout << (ok ? "OK 979" : "FAIL 979") << "\n";
}
