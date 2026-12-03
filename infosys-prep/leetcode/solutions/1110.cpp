// LC 1110 Delete Nodes And Return Forest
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
    unordered_set<int> del;
    vector<TreeNode*> roots;
    // returns the node to keep in the parent's slot (nullptr if this node is deleted)
    TreeNode* go(TreeNode* node, bool parentGone) {
        if (!node) return nullptr;
        bool gone = del.count(node->val);
        if (!gone && parentGone) roots.push_back(node);   // a surviving node under a deleted parent starts a new tree
        node->left = go(node->left, gone);
        node->right = go(node->right, gone);
        return gone ? nullptr : node;
    }
public:
    vector<TreeNode*> delNodes(TreeNode* root, vector<int>& to_delete) {
        del = unordered_set<int>(to_delete.begin(), to_delete.end());
        roots.clear();
        go(root, true);                                   // the root behaves as if its parent were deleted
        return roots;
    }
};
// ---- tests ----
const int NUL = INT_MIN;
TreeNode* build(const vector<int>& a) {              // LeetCode level-order format
    if (a.empty() || a[0] == NUL) return nullptr;
    TreeNode* root = new TreeNode(a[0]); queue<TreeNode*> q; q.push(root); size_t i = 1;
    while (!q.empty() && i < a.size()) {
        TreeNode* t = q.front(); q.pop();
        if (i < a.size() && a[i] != NUL) { t->left = new TreeNode(a[i]); q.push(t->left); }
        i++;
        if (i < a.size() && a[i] != NUL) { t->right = new TreeNode(a[i]); q.push(t->right); }
        i++;
    }
    return root;
}
string ser(TreeNode* t) { return t ? "(" + to_string(t->val) + ser(t->left) + ser(t->right) + ")" : "#"; }
vector<TreeNode*> randomTree(mt19937& rng, int n, int lo, int hi, bool distinctVals) {   // nodes[0] is the root
    vector<int> vals(n);
    if (distinctVals) { vector<int> pool(hi - lo + 1); iota(pool.begin(), pool.end(), lo); shuffle(pool.begin(), pool.end(), rng); for (int i = 0; i < n; i++) vals[i] = pool[i]; }
    else for (auto &v : vals) v = lo + (int)(rng() % (hi - lo + 1));
    vector<TreeNode*> nodes{new TreeNode(vals[0])};
    for (int v = 1; v < n; v++)
        while (true) {
            TreeNode* p = nodes[rng() % nodes.size()]; TreeNode*& slot = rng() % 2 ? p->left : p->right;
            if (!slot) { slot = new TreeNode(vals[v]); nodes.push_back(slot); break; }
        }
    return nodes;
}
vector<string> sortedSer(const vector<TreeNode*>& f) { vector<string> v; for (auto t : f) v.push_back(ser(t)); sort(v.begin(), v.end()); return v; }
// brute on an untouched copy: serialise each surviving subtree, treating deleted nodes as empty
string serSkip(TreeNode* t, const set<int>& d) { return (!t || d.count(t->val)) ? "#" : "(" + to_string(t->val) + serSkip(t->left, d) + serSkip(t->right, d) + ")"; }
vector<string> brute(TreeNode* root, const set<int>& d) {
    vector<string> v;
    function<void(TreeNode*, bool)> go = [&](TreeNode* t, bool pg) { if (!t) return; bool g = d.count(t->val); if (!g && pg) v.push_back(serSkip(t, d)); go(t->left, g); go(t->right, g); };
    go(root, true); sort(v.begin(), v.end()); return v;
}
int main() {
    bool ok = true;
    { vector<int> d{3,5}; auto f = Solution().delNodes(build({1,2,3,4,5,6,7}), d);
      ok &= sortedSer(f) == sortedSer({build({1,2,NUL,4}), build({6}), build({7})}); }
    { vector<int> d{3}; auto f = Solution().delNodes(build({1,2,4,NUL,3}), d);
      ok &= sortedSer(f) == sortedSer({build({1,2,4})}); }
    if (!ok) cout << "FAIL 1110 example\n";
    mt19937 rng(53);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 12; auto a = randomTree(rng, n, 1, 20, true);
        vector<int> d; set<int> ds; for (int v = 1; v <= 20; v++) if (rng() % 3 == 0) { d.push_back(v); ds.insert(v); }
        auto want = brute(a[0], ds);                 // computed first: the brute does not modify the tree
        if (sortedSer(Solution().delNodes(a[0], d)) != want) { ok = false; cout << "FAIL 1110 brute\n"; }
    }
    if (ok) cout << "OK 1110\n";
}
