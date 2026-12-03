// LC 2196 Create Binary Tree From Descriptions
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
    TreeNode* createBinaryTree(vector<vector<int>>& descriptions) {
        unordered_map<int, TreeNode*> node;          // value -> its node (create on first sight)
        unordered_set<int> isChild;
        auto get = [&](int v) {
            auto it = node.find(v);
            if (it != node.end()) return it->second;
            return node[v] = new TreeNode(v);
        };
        for (auto& d : descriptions) {
            TreeNode* p = get(d[0]);
            TreeNode* c = get(d[1]);
            if (d[2] == 1) p->left = c; else p->right = c;
            isChild.insert(d[1]);
        }
        for (auto& d : descriptions)                 // the root is the only parent that is never a child
            if (!isChild.count(d[0])) return node[d[0]];
        return nullptr;
    }
};
// ---- tests ----
string serialize(TreeNode* r) {                      // LeetCode level-order format
    vector<string> out; queue<TreeNode*> q; q.push(r);
    while (!q.empty()) {
        TreeNode* t = q.front(); q.pop();
        if (!t) { out.push_back("null"); continue; }
        out.push_back(to_string(t->val)); q.push(t->left); q.push(t->right);
    }
    while (!out.empty() && out.back() == "null") out.pop_back();
    string s = "[";
    for (size_t i = 0; i < out.size(); i++) s += (i ? "," : "") + out[i];
    return s + "]";
}
int main() {
    bool ok = true;
    { vector<vector<int>> d{{20,15,1},{20,17,0},{50,20,1},{50,80,0},{80,19,1}};
      ok &= serialize(Solution().createBinaryTree(d)) == "[50,20,80,15,17,19]"; }
    { vector<vector<int>> d{{1,2,1},{2,3,0},{3,4,1}};
      ok &= serialize(Solution().createBinaryTree(d)) == "[1,2,null,null,3,4]"; }
    cout << (ok ? "OK 2196" : "FAIL 2196") << "\n";
}
