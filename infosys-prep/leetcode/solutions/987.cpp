// LC 987 Vertical Order Traversal of a Binary Tree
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
    vector<array<int,3>> cells;   // (col, row, val) for every node
    void dfs(TreeNode* node, int row, int col) {
        if (!node) return;
        cells.push_back({col, row, node->val});
        dfs(node->left, row + 1, col - 1);
        dfs(node->right, row + 1, col + 1);
    }
public:
    vector<vector<int>> verticalTraversal(TreeNode* root) {
        cells.clear();
        dfs(root, 0, 0);
        sort(cells.begin(), cells.end());   // by column, then row, then value: exactly the required order
        vector<vector<int>> res;
        for (int i = 0; i < (int)cells.size(); i++) {
            if (i == 0 || cells[i][0] != cells[i - 1][0]) res.push_back({});   // new column starts
            res.back().push_back(cells[i][2]);
        }
        return res;
    }
};
// ---- tests ----
TreeNode* build(const vector<int>& v) {   // level order, -1 = null
    if (v.empty() || v[0] == -1) return nullptr;
    TreeNode* root = new TreeNode(v[0]); queue<TreeNode*> q; q.push(root); size_t i = 1;
    while (!q.empty() && i < v.size()) {
        TreeNode* t = q.front(); q.pop();
        if (i < v.size() && v[i] != -1) { t->left = new TreeNode(v[i]); q.push(t->left); } i++;
        if (i < v.size() && v[i] != -1) { t->right = new TreeNode(v[i]); q.push(t->right); } i++;
    }
    return root;
}
vector<vector<int>> brute(TreeNode* root) {   // BFS with nested ordered maps
    map<int, map<int, multiset<int>>> m; queue<tuple<TreeNode*,int,int>> q; q.push({root, 0, 0});
    while (!q.empty()) { auto [t, r, c] = q.front(); q.pop(); m[c][r].insert(t->val);
        if (t->left) q.push({t->left, r + 1, c - 1});
        if (t->right) q.push({t->right, r + 1, c + 1});
    }
    vector<vector<int>> res;
    for (auto& [c, rows] : m) { res.push_back({}); for (auto& [r, s] : rows) for (int x : s) res.back().push_back(x); }
    return res;
}
int main() {
    bool ok = true;
    ok &= Solution().verticalTraversal(build({3,9,20,-1,-1,15,7})) == vector<vector<int>>{{9},{3,15},{20},{7}};
    ok &= Solution().verticalTraversal(build({1,2,3,4,5,6,7})) == vector<vector<int>>{{4},{2},{1,5,6},{3},{7}};
    ok &= Solution().verticalTraversal(build({1,2,3,4,6,5,7})) == vector<vector<int>>{{4},{2},{1,5,6},{3},{7}};
    mt19937 rng(20);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 15; vector<int> v(n); for (auto& x : v) x = rng() % 4 == 0 ? -1 : (int)(rng() % 10);
        v[0] = rng() % 10;
        TreeNode* r = build(v);
        if (Solution().verticalTraversal(r) != brute(r)) ok = false;
    }
    cout << (ok ? "OK 987" : "FAIL 987") << "\n";
}
