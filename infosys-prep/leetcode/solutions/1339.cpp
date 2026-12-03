// LC 1339 Maximum Product of Splitted Binary Tree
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
    vector<long long> subSums;            // sum of every subtree
    long long sumTree(TreeNode* node) {
        if (!node) return 0;
        long long s = node->val + sumTree(node->left) + sumTree(node->right);
        subSums.push_back(s);
        return s;
    }
public:
    int maxProduct(TreeNode* root) {
        subSums.clear();
        long long total = sumTree(root);
        long long best = 0;
        // cutting the edge above a subtree with sum s leaves parts s and total - s
        for (long long s : subSums) best = max(best, s * (total - s));
        return best % 1000000007;          // maximise first, take the mod only at the end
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
long long sumOf(TreeNode* r) { return r ? r->val + sumOf(r->left) + sumOf(r->right) : 0; }
void allNodes(TreeNode* r, vector<TreeNode*>& out) { if (!r) return; out.push_back(r); allNodes(r->left, out); allNodes(r->right, out); }
int main() {
    bool ok = true;
    ok &= Solution().maxProduct(build("[1,2,3,4,5,6]")) == 110;
    ok &= Solution().maxProduct(build("[1,null,2,3,4,null,null,5,6]")) == 90;
    mt19937 rng(103);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 2 + rng() % 12; vector<int> vals(n); for (auto& v : vals) v = 1 + rng() % 10000;
        TreeNode* r = randTree(rng, vals);
        vector<TreeNode*> nodes; allNodes(r, nodes); long long want = 0;
        for (TreeNode* p : nodes) for (TreeNode** c : {&p->left, &p->right}) if (*c) {
            TreeNode* cut = *c; *c = nullptr;                          // actually remove the edge
            want = max(want, sumOf(r) * sumOf(cut)); *c = cut;
        }
        if (Solution().maxProduct(r) != want % 1000000007) ok = false;
    }
    cout << (ok ? "OK 1339" : "FAIL 1339") << "\n";
}
