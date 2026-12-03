// LC 2583 Kth Largest Sum in a Binary Tree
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
    long long kthLargestLevelSum(TreeNode* root, int k) {
        vector<long long> sums;                 // one sum per level (up to 1e5 * 1e6: long long)
        queue<TreeNode*> q;
        q.push(root);
        while (!q.empty()) {
            long long s = 0;
            for (int sz = q.size(); sz > 0; sz--) {   // process exactly one level
                TreeNode* node = q.front(); q.pop();
                s += node->val;
                if (node->left) q.push(node->left);
                if (node->right) q.push(node->right);
            }
            sums.push_back(s);
        }
        if ((int)sums.size() < k) return -1;
        nth_element(sums.begin(), sums.begin() + (k - 1), sums.end(), greater<long long>());
        return sums[k - 1];
    }
};
// ---- tests ----
TreeNode* build(const vector<string>& v) {   // LeetCode level-order, "null" for missing
    if (v.empty() || v[0] == "null") return nullptr;
    TreeNode* root = new TreeNode(stoi(v[0])); queue<TreeNode*> q; q.push(root); size_t i = 1;
    while (!q.empty() && i < v.size()) {
        TreeNode* nd = q.front(); q.pop();
        if (i < v.size() && v[i] != "null") { nd->left = new TreeNode(stoi(v[i])); q.push(nd->left); } i++;
        if (i < v.size() && v[i] != "null") { nd->right = new TreeNode(stoi(v[i])); q.push(nd->right); } i++;
    }
    return root;
}
void dfs(TreeNode* t, int d, map<int, long long>& m) { if (!t) return; m[d] += t->val; dfs(t->left, d + 1, m); dfs(t->right, d + 1, m); }
long long brute(TreeNode* r, int k) {
    map<int, long long> m; dfs(r, 0, m); vector<long long> v; for (auto& [d, s] : m) v.push_back(s);
    sort(v.rbegin(), v.rend()); return (int)v.size() < k ? -1 : v[k - 1];
}
int main() {
    bool ok = true;
    ok &= Solution().kthLargestLevelSum(build({"5","8","9","2","1","3","7","4","6"}), 2) == 13;
    ok &= Solution().kthLargestLevelSum(build({"1","2","null","3"}), 1) == 3;
    mt19937 rng(139);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 2 + rng() % 12; vector<TreeNode*> nodes{new TreeNode(1 + rng() % 20)};
        for (int i = 1; i < n; i++) {   // attach to a random free slot
            while (true) {
                TreeNode* p = nodes[rng() % nodes.size()];
                TreeNode*& slot = (rng() % 2) ? p->left : p->right;
                if (!slot) { slot = new TreeNode(1 + rng() % 20); nodes.push_back(slot); break; }
            }
        }
        int k = 1 + rng() % n;
        if (Solution().kthLargestLevelSum(nodes[0], k) != brute(nodes[0], k)) ok = false;
    }
    cout << (ok ? "OK 2583" : "FAIL 2583") << "\n";
}
