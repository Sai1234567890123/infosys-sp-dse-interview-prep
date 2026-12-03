// LC 652 Find Duplicate Subtrees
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
    map<tuple<int,int,int>, int> idOf;   // (left id, value, right id) -> subtree id
    unordered_map<int, int> seen;        // subtree id -> how many times seen
    vector<TreeNode*> res;
    int getId(TreeNode* node) {          // post-order: equal ids <=> identical subtrees
        if (!node) return 0;             // id 0 = empty tree
        auto key = make_tuple(getId(node->left), node->val, getId(node->right));
        auto it = idOf.find(key);
        int id;
        if (it != idOf.end()) id = it->second;
        else { id = idOf.size() + 1; idOf[key] = id; }   // new shape gets a fresh id
        if (++seen[id] == 2) res.push_back(node);   // report each shape once, on its 2nd sighting
        return id;
    }
public:
    vector<TreeNode*> findDuplicateSubtrees(TreeNode* root) {
        getId(root);
        return res;
    }
};
// ---- tests ----
const int NUL = INT_MIN;
TreeNode* build(const vector<int>& v) {
    if (v.empty() || v[0] == NUL) return nullptr;
    TreeNode* root = new TreeNode(v[0]); queue<TreeNode*> q; q.push(root); size_t i = 1;
    while (!q.empty() && i < v.size()) {
        TreeNode* t = q.front(); q.pop();
        if (i < v.size() && v[i] != NUL) { t->left = new TreeNode(v[i]); q.push(t->left); } i++;
        if (i < v.size() && v[i] != NUL) { t->right = new TreeNode(v[i]); q.push(t->right); } i++;
    }
    return root;
}
string ser(TreeNode* t) { return t ? "(" + ser(t->left) + to_string(t->val) + ser(t->right) + ")" : "#"; }
set<string> asSet(const vector<TreeNode*>& v) { set<string> s; for (auto t : v) s.insert(ser(t)); return s; }
void allNodes(TreeNode* t, vector<TreeNode*>& out) { if (!t) return; out.push_back(t); allNodes(t->left, out); allNodes(t->right, out); }
bool same(TreeNode* a, TreeNode* b) { if (!a || !b) return a == b; return a->val == b->val && same(a->left, b->left) && same(a->right, b->right); }
int main() {
    bool ok = true;
    vector<pair<vector<int>, vector<vector<int>>>> ex = {
        {{1,2,3,4,NUL,2,4,NUL,NUL,4}, {{2,4},{4}}}, {{2,1,1}, {{1}}}, {{2,2,2,3,NUL,3,NUL}, {{2,3},{3}}}};
    for (auto& [t, e] : ex) {
        set<string> want; for (auto& x : e) want.insert(ser(build(x)));
        if (asSet(Solution().findDuplicateSubtrees(build(t))) != want) { ok = false; printf("FAIL 652 example\n"); }
    }
    mt19937 rng(24);
    for (int it = 0; it < 300; it++) {
        int n = rng()%12+1; vector<TreeNode*> nodes{new TreeNode(rng()%3)};
        for (int i = 1; i < n; i++) { TreeNode* p = nodes[rng()%nodes.size()]; TreeNode* c = new TreeNode(rng()%3); if (!p->left && (rng()&1)) p->left = c; else if (!p->right) p->right = c; else if (!p->left) p->left = c; else continue; nodes.push_back(c); }
        TreeNode* root = nodes[0]; vector<TreeNode*> all; allNodes(root, all);
        set<string> want;   // brute: compare every pair of subtrees
        for (size_t i = 0; i < all.size(); i++) for (size_t j = i+1; j < all.size(); j++) if (same(all[i], all[j])) want.insert(ser(all[i]));
        auto got = Solution().findDuplicateSubtrees(root);
        if (asSet(got) != want || got.size() != want.size()) { ok = false; printf("FAIL 652 brute\n"); break; }
    }
    if (ok) printf("OK 652\n");
}
