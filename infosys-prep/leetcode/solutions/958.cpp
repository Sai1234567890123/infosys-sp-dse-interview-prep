// LC 958 Check Completeness of a Binary Tree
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
public:
    bool isCompleteTree(TreeNode* root) {
        // BFS that also enqueues null children: in a complete tree,
        // once we meet the first null, everything after it must be null too
        queue<TreeNode*> q; q.push(root);
        bool seenNull = false;
        while (!q.empty()) {
            TreeNode* t = q.front(); q.pop();
            if (!t) { seenNull = true; continue; }
            if (seenNull) return false;      // a real node after a gap
            q.push(t->left);
            q.push(t->right);
        }
        return true;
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
bool brute(TreeNode* root, int n) {      // heap numbering: complete iff max index == n
    long long mx = 0; function<void(TreeNode*, long long)> go = [&](TreeNode* t, long long i) {
        if (!t) return;
        mx = max(mx, i); go(t->left, 2 * i); go(t->right, 2 * i + 1);
    };
    go(root, 1); return mx == n;
}
int main() {
    bool ok = true;
    ok &= Solution().isCompleteTree(build({1,2,3,4,5,6})) == true;
    ok &= Solution().isCompleteTree(build({1,2,3,4,5,NUL,7})) == false;
    mt19937 rng(41);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 12; auto nodes = randomTree(n, rng);
        if (Solution().isCompleteTree(nodes[0]) != brute(nodes[0], n)) { ok = false; cout << "FAIL 958 case\n"; }
    }
    for (int n = 1; n <= 20 && ok; n++) {        // make sure true cases are hit: build perfect-prefix trees
        vector<int> v(n); iota(v.begin(), v.end(), 1);
        ok &= Solution().isCompleteTree(build(v)) == true;
    }
    cout << (ok ? "OK 958" : "FAIL 958") << "\n";
}
