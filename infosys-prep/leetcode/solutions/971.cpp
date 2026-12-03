// LC 971 Flip Binary Tree To Match Preorder Traversal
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
    vector<int> flipped;
    int idx = 0;
    bool dfs(TreeNode* node, const vector<int>& voyage) {
        if (!node) return true;
        if (node->val != voyage[idx++]) return false;       // preorder must visit this value now
        if (node->left && node->left->val != voyage[idx]) {  // the next value must come from the right child
            flipped.push_back(node->val);                    // forced flip
            return dfs(node->right, voyage) && dfs(node->left, voyage);
        }
        return dfs(node->left, voyage) && dfs(node->right, voyage);
    }
public:
    vector<int> flipMatchVoyage(TreeNode* root, vector<int>& voyage) {
        flipped.clear(); idx = 0;
        if (!dfs(root, voyage)) return {-1};
        return flipped;
    }
};
// ---- tests ----
const int NUL = INT_MIN;
TreeNode* buildTree(const vector<int>& v) {   // LeetCode level-order format, NUL = null
    if (v.empty() || v[0] == NUL) return nullptr;
    TreeNode* root = new TreeNode(v[0]); queue<TreeNode*> q; q.push(root); size_t i = 1;
    while (!q.empty() && i < v.size()) {
        TreeNode* cur = q.front(); q.pop();
        if (i < v.size() && v[i] != NUL) { cur->left = new TreeNode(v[i]); q.push(cur->left); } i++;
        if (i < v.size() && v[i] != NUL) { cur->right = new TreeNode(v[i]); q.push(cur->right); } i++;
    }
    return root;
}
void preorder(TreeNode* t, const set<int>& flip, vector<int>& out) {   // preorder with chosen nodes flipped
    if (!t) return;
    out.push_back(t->val);
    if (flip.count(t->val)) { preorder(t->right, flip, out); preorder(t->left, flip, out); }
    else { preorder(t->left, flip, out); preorder(t->right, flip, out); }
}
int main() {
    bool ok = true;
    { vector<int> v{2,1}; ok &= Solution().flipMatchVoyage(buildTree({1,2}), v) == vector<int>({-1}); }
    { vector<int> v{1,3,2}; ok &= Solution().flipMatchVoyage(buildTree({1,2,3}), v) == vector<int>({1}); }
    { vector<int> v{1,2,3}; ok &= Solution().flipMatchVoyage(buildTree({1,2,3}), v) == vector<int>({}); }
    mt19937 rng(971);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 7;
        vector<int> vals(n); iota(vals.begin(), vals.end(), 1); shuffle(vals.begin(), vals.end(), rng);
        vector<TreeNode*> nodes{new TreeNode(vals[0])};
        for (int i = 1; i < n; i++) {                        // attach to a random free child slot
            while (true) {
                TreeNode* p = nodes[rng() % nodes.size()];
                TreeNode*& slot = (rng() % 2) ? p->left : p->right;
                if (!slot) { slot = new TreeNode(vals[i]); nodes.push_back(slot); break; }
            }
        }
        TreeNode* root = nodes[0];
        vector<int> voyage;
        if (rng() % 2) { voyage = vals; shuffle(voyage.begin(), voyage.end(), rng); }
        else { set<int> fl; for (int x : vals) if (rng() % 2) fl.insert(x); preorder(root, fl, voyage); }
        // brute: smallest subset of nodes whose flipping gives voyage
        int best = -1;
        for (int mask = 0; mask < (1 << n); mask++) {
            set<int> fl; for (int i = 0; i < n; i++) if (mask >> i & 1) fl.insert(vals[i]);
            vector<int> pre; preorder(root, fl, pre);
            if (pre == voyage && (best == -1 || (int)fl.size() < best)) best = fl.size();
        }
        vector<int> got = Solution().flipMatchVoyage(root, voyage);
        if (best == -1) { if (got != vector<int>({-1})) { ok = false; cout << "FAIL 971 brute (should be -1)\n"; } }
        else {
            set<int> fl(got.begin(), got.end()); vector<int> pre; preorder(root, fl, pre);
            if (pre != voyage || (int)got.size() != best) { ok = false; cout << "FAIL 971 brute\n"; }
        }
    }
    cout << (ok ? "OK 971" : "FAIL 971") << "\n";
}
