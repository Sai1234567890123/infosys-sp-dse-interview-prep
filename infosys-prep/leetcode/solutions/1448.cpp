// LC 1448 Count Good Nodes in Binary Tree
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
    // count good nodes in this subtree, given the largest value on the path above it
    int dfs(TreeNode* node, int maxAbove) {
        if (!node) return 0;
        int good = node->val >= maxAbove ? 1 : 0;   // nothing on the path is bigger
        int m = max(maxAbove, node->val);
        return good + dfs(node->left, m) + dfs(node->right, m);
    }
public:
    int goodNodes(TreeNode* root) {
        return dfs(root, INT_MIN);
    }
};
// ---- tests ----
TreeNode* build(const string& s) {   // LeetCode level-order string -> tree
    vector<string> tok; string cur;
    for (char c : s) {
        if (c == '[' || c == ']' || c == ' ') continue;
        if (c == ',') { tok.push_back(cur); cur.clear(); } else cur += c;
    }
    if (!cur.empty()) tok.push_back(cur);
    if (tok.empty() || tok[0] == "null") return nullptr;
    TreeNode* root = new TreeNode(stoi(tok[0]));
    queue<TreeNode*> q; q.push(root); size_t i = 1;
    while (!q.empty() && i < tok.size()) {
        TreeNode* n = q.front(); q.pop();
        if (i < tok.size() && tok[i] != "null") { n->left = new TreeNode(stoi(tok[i])); q.push(n->left); } i++;
        if (i < tok.size() && tok[i] != "null") { n->right = new TreeNode(stoi(tok[i])); q.push(n->right); } i++;
    }
    return root;
}
string ser(TreeNode* root) {         // tree -> LeetCode level-order string
    vector<string> out; queue<TreeNode*> q; q.push(root);
    while (!q.empty()) {
        TreeNode* n = q.front(); q.pop();
        if (!n) { out.push_back("null"); continue; }
        out.push_back(to_string(n->val)); q.push(n->left); q.push(n->right);
    }
    while (!out.empty() && out.back() == "null") out.pop_back();
    string s = "[";
    for (size_t i = 0; i < out.size(); i++) { if (i) s += ","; s += out[i]; }
    return s + "]";
}
TreeNode* randTree(mt19937& rng, const vector<int>& vals) {  // random shape, given values
    vector<TreeNode*> nodes{new TreeNode(vals[0])};
    for (size_t i = 1; i < vals.size(); i++) {
        while (true) {
            TreeNode* p = nodes[rng() % nodes.size()];
            TreeNode*& slot = (rng() % 2) ? p->left : p->right;
            if (!slot) { slot = new TreeNode(vals[i]); nodes.push_back(slot); break; }
        }
    }
    return nodes[0];
}
int main() {
    bool ok = true;
    ok &= Solution().goodNodes(build("[3,1,4,3,null,1,5]")) == 4;
    ok &= Solution().goodNodes(build("[3,3,null,4,2]")) == 3;
    ok &= Solution().goodNodes(build("[1]")) == 1;
    mt19937 rng(5);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 1 + rng() % 15; vector<int> vals(n); for (auto& v : vals) v = (int)(rng() % 9) - 4;
        TreeNode* r = randTree(rng, vals);
        // brute: store each node's root path explicitly
        int want = 0; vector<pair<TreeNode*, vector<int>>> st{{r, {}}};
        while (!st.empty()) {
            auto [x, path] = st.back(); st.pop_back();
            bool g = true; for (int v : path) if (v > x->val) g = false;
            want += g; path.push_back(x->val);
            if (x->left) st.push_back({x->left, path});
            if (x->right) st.push_back({x->right, path});
        }
        if (Solution().goodNodes(r) != want) ok = false;
    }
    cout << (ok ? "OK 1448" : "FAIL 1448") << "\n";
}
