// LC 988 Smallest String Starting From Leaf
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
    string best;
    bool found = false;
    void dfs(TreeNode* node, string& path) {
        if (!node) return;
        path.push_back('a' + node->val);           // path holds root -> node
        if (!node->left && !node->right) {
            string s(path.rbegin(), path.rend());    // leaf -> root string
            if (!found || s < best) { best = s; found = true; }
        }
        dfs(node->left, path);
        dfs(node->right, path);
        path.pop_back();                             // backtrack
    }
public:
    string smallestFromLeaf(TreeNode* root) {
        string path;
        dfs(root, path);
        return best;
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
string brute(TreeNode* root) {
    // collect parent pointers, then walk up from every leaf
    map<TreeNode*, TreeNode*> par; vector<TreeNode*> leaves;
    vector<TreeNode*> st{root}; par[root] = nullptr;
    while (!st.empty()) {
        TreeNode* c = st.back(); st.pop_back();
        if (!c->left && !c->right) leaves.push_back(c);
        if (c->left) { par[c->left] = c; st.push_back(c->left); }
        if (c->right) { par[c->right] = c; st.push_back(c->right); }
    }
    string best = "~";
    for (TreeNode* l : leaves) { string s; for (TreeNode* c = l; c; c = par[c]) s += char('a' + c->val); best = min(best, s); }
    return best;
}
int main() {
    bool ok = true;
    vector<pair<vector<int>, string>> tests = {
        {{0,1,2,3,4,3,4}, "dba"},
        {{25,1,3,1,3,0,2}, "adz"},
        {{2,2,1,NUL,1,0,NUL,0}, "abc"},
    };
    for (auto& [v, exp] : tests) {
        string got = Solution().smallestFromLeaf(build(v));
        if (got != exp) { ok = false; cout << "FAIL 988 got " << got << " exp " << exp << "\n"; }
    }
    mt19937 rng(988);
    for (int t = 0; t < 500 && ok; t++) {
        int n = rng() % 12 + 1;
        vector<int> v(n);
        for (int i = 0; i < n; i++) v[i] = (i > 0 && rng() % 3 == 0) ? NUL : (int)(rng() % 3);
        TreeNode* r = build(v);
        string a = Solution().smallestFromLeaf(r), b = brute(r);
        if (a != b) { ok = false; cout << "FAIL 988 random got " << a << " exp " << b << "\n"; }
    }
    if (ok) cout << "OK 988\n";
}
