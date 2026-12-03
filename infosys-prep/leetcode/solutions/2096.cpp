// LC 2096 Step-By-Step Directions From a Binary Tree Node to Another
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
    // Moves from root down to the node with value target ("" if target is the root). Iterative: depth can be 1e5.
    string pathTo(TreeNode* root, int target) {
        unordered_map<int, pair<int,char>> up;    // child value -> (parent value, 'L' or 'R')
        vector<TreeNode*> st{root};
        while (!st.empty()) {
            TreeNode* t = st.back(); st.pop_back();
            if (t->val == target) break;
            if (t->left)  { up[t->left->val]  = {t->val, 'L'}; st.push_back(t->left); }
            if (t->right) { up[t->right->val] = {t->val, 'R'}; st.push_back(t->right); }
        }
        string p;
        for (int v = target; v != root->val; v = up[v].first) p += up[v].second;
        reverse(p.begin(), p.end());
        return p;
    }
public:
    string getDirections(TreeNode* root, int startValue, int destValue) {
        string a = pathTo(root, startValue), b = pathTo(root, destValue);
        size_t i = 0;
        while (i < a.size() && i < b.size() && a[i] == b[i]) i++;    // shared part = path to the LCA
        return string(a.size() - i, 'U') + b.substr(i);               // climb to the LCA, then go down
    }
};
// ---- tests ----
TreeNode* build(const vector<string>& v) {
    if (v.empty()) return nullptr;
    TreeNode* root = new TreeNode(stoi(v[0])); queue<TreeNode*> q; q.push(root); size_t i = 1;
    while (!q.empty() && i < v.size()) {
        TreeNode* t = q.front(); q.pop();
        if (i < v.size() && v[i] != "null") { t->left = new TreeNode(stoi(v[i])); q.push(t->left); } i++;
        if (i < v.size() && v[i] != "null") { t->right = new TreeNode(stoi(v[i])); q.push(t->right); } i++;
    }
    return root;
}
string brute(TreeNode* root, int s, int t) {
    // BFS on the tree as an undirected graph, recording the move used to reach each node.
    map<int, vector<pair<int,char>>> adj; vector<TreeNode*> st{root};
    while (!st.empty()) {
        TreeNode* x = st.back(); st.pop_back();
        for (auto [c, d] : {make_pair(x->left, 'L'), make_pair(x->right, 'R')}) if (c) {
            adj[x->val].push_back({c->val, d}); adj[c->val].push_back({x->val, 'U'}); st.push_back(c);
        }
    }
    map<int, string> path; path[s] = ""; queue<int> q; q.push(s);
    while (!q.empty()) { int x = q.front(); q.pop(); for (auto [y, d] : adj[x]) if (!path.count(y)) { path[y] = path[x] + d; q.push(y); } }
    return path[t];
}
int main() {
    bool ok = true;
    auto chk = [&](TreeNode* root, int s, int t, string exp) {
        string got = Solution().getDirections(root, s, t);
        if (got != exp) { ok = false; cout << "FAIL 2096 got " << got << " exp " << exp << "\n"; }
    };
    chk(build({"5","1","2","3","null","6","4"}), 3, 6, "UURL");
    chk(build({"2","1"}), 2, 1, "L");
    mt19937 rng(89);
    for (int it = 0; it < 500; it++) {
        int n = 2 + rng() % 12;
        vector<int> vals(n); iota(vals.begin(), vals.end(), 1); shuffle(vals.begin(), vals.end(), rng);
        vector<TreeNode*> nodes{new TreeNode(vals[0])};
        while ((int)nodes.size() < n) {
            TreeNode* p = nodes[rng() % nodes.size()]; TreeNode*& slot = (rng() % 2) ? p->left : p->right;
            if (!slot) { slot = new TreeNode(vals[nodes.size()]); nodes.push_back(slot); }
        }
        int s = 1 + rng() % n, t; do { t = 1 + rng() % n; } while (t == s);
        chk(nodes[0], s, t, brute(nodes[0], s, t));
    }
    { // deep chain (depth 1e5) to make sure nothing recurses too deep
        TreeNode* root = new TreeNode(1); TreeNode* cur = root;
        for (int v = 2; v <= 100000; v++) { cur->left = new TreeNode(v); cur = cur->left; }
        string r = Solution().getDirections(root, 100000, 1);
        if (r != string(99999, 'U')) { ok = false; cout << "FAIL 2096 deep\n"; }
    }
    cout << (ok ? "OK 2096" : "FAIL 2096") << "\n";
}
