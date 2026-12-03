// LC 654 Maximum Binary Tree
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
    TreeNode* constructMaximumBinaryTree(vector<int>& nums) {
        // stack keeps the right spine of the tree built so far, values decreasing bottom to top
        vector<TreeNode*> st;
        for (int x : nums) {
            TreeNode* node = new TreeNode(x);
            TreeNode* last = nullptr;
            while (!st.empty() && st.back()->val < x) {   // smaller nodes on the spine go under x
                last = st.back(); st.pop_back();
            }
            node->left = last;                            // the biggest popped node is x's left child
            if (!st.empty()) st.back()->right = node;     // x hangs to the right of the next bigger node
            st.push_back(node);
        }
        return st.front();                                // bottom of the stack = overall maximum
    }
};
// ---- tests ----
TreeNode* bruteBuild(vector<int>& a, int l, int r) {   // the recursive definition, O(n^2)
    if (l > r) return nullptr;
    int m = l; for (int i = l; i <= r; i++) if (a[i] > a[m]) m = i;
    return new TreeNode(a[m], bruteBuild(a, l, m - 1), bruteBuild(a, m + 1, r));
}
string ser(TreeNode* r) {
    vector<string> out; queue<TreeNode*> q; q.push(r);
    while (!q.empty()) { TreeNode* t = q.front(); q.pop(); if (!t) { out.push_back("null"); continue; } out.push_back(to_string(t->val)); q.push(t->left); q.push(t->right); }
    while (!out.empty() && out.back() == "null") out.pop_back();
    string s = "["; for (size_t i = 0; i < out.size(); i++) s += (i ? "," : "") + out[i]; return s + "]";
}
int main() {
    bool ok = true;
    { vector<int> a{3,2,1,6,0,5}; ok &= ser(Solution().constructMaximumBinaryTree(a)) == "[6,3,5,null,2,0,null,null,1]"; }
    { vector<int> a{3,2,1}; ok &= ser(Solution().constructMaximumBinaryTree(a)) == "[3,null,2,null,1]"; }
    if (!ok) { cout << "FAIL 654 examples\n"; return 0; }
    mt19937 rng(151);
    for (int it = 0; it < 400; it++) {
        int n = 1 + rng() % 15; vector<int> a(30); iota(a.begin(), a.end(), 0); shuffle(a.begin(), a.end(), rng); a.resize(n);
        if (ser(Solution().constructMaximumBinaryTree(a)) != ser(bruteBuild(a, 0, n - 1))) { cout << "FAIL 654 brute\n"; return 0; }
    }
    cout << "OK 654\n";
}
