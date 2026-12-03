// LC 113 Path Sum II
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
    vector<vector<int>> res;
    vector<int> path;
    void dfs(TreeNode* node, int remain) {
        if (!node) return;
        path.push_back(node->val);                 // choose
        remain -= node->val;
        if (!node->left && !node->right) {
            if (remain == 0) res.push_back(path);  // root-to-leaf path with the right sum
        } else {
            dfs(node->left, remain);
            dfs(node->right, remain);
        }
        path.pop_back();                           // un-choose (backtrack)
    }
public:
    vector<vector<int>> pathSum(TreeNode* root, int targetSum) {
        res.clear(); path.clear();
        dfs(root, targetSum);
        return res;
    }
};
// ---- tests ----
const int NUL = INT_MIN;
TreeNode* build(const vector<int>& v) {
    if (v.empty() || v[0] == NUL) return nullptr;
    TreeNode* root = new TreeNode(v[0]);
    queue<TreeNode*> q; q.push(root);
    size_t i = 1;
    while (!q.empty() && i < v.size()) {
        TreeNode* c = q.front(); q.pop();
        if (i < v.size() && v[i] != NUL) { c->left = new TreeNode(v[i]); q.push(c->left); } i++;
        if (i < v.size() && v[i] != NUL) { c->right = new TreeNode(v[i]); q.push(c->right); } i++;
    }
    return root;
}
// brute: BFS carrying whole paths, keep leaf paths with the right sum (left-to-right order kept by sorting)
vector<vector<int>> brute(TreeNode* root, int t) {
    vector<vector<int>> out;
    if (!root) return out;
    // iterative preorder with explicit path copies
    vector<pair<TreeNode*, vector<int>>> st{{root, {root->val}}};
    while (!st.empty()) {
        auto [n, p] = st.back(); st.pop_back();
        if (!n->left && !n->right) { if (accumulate(p.begin(), p.end(), 0) == t) out.push_back(p); continue; }
        if (n->right) { auto q = p; q.push_back(n->right->val); st.push_back({n->right, q}); }
        if (n->left) { auto q = p; q.push_back(n->left->val); st.push_back({n->left, q}); }
    }
    return out;
}
int main() {
    bool ok = true;
    auto chk = [&](vector<int> v, int t, vector<vector<int>> want, const char* tag) {
        auto r = Solution().pathSum(build(v), t);
        if (r != want) { ok = false; cout << "FAIL 113 " << tag << "\n"; }
    };
    chk({5,4,8,11,NUL,13,4,7,2,NUL,NUL,5,1}, 22, {{5,4,11,2},{5,8,4,5}}, "ex1");
    chk({1,2,3}, 5, {}, "ex2");
    chk({1,2}, 0, {}, "ex3");
    chk({}, 0, {}, "empty");
    mt19937 rng(13);
    for (int it = 0; it < 400 && ok; it++) {
        int n = rng() % 15;
        vector<int> v(n);
        for (int i = 0; i < n; i++) v[i] = (i > 0 && rng() % 4 == 0) ? NUL : (int)(rng() % 7) - 3;
        TreeNode* r = build(v);
        int t = (int)(rng() % 9) - 4;
        auto want = brute(r, t);
        auto got = Solution().pathSum(r, t);
        if (got != want) { ok = false; cout << "FAIL 113 brute\n"; }
    }
    cout << (ok ? "OK 113" : "FAIL 113") << "\n";
}
