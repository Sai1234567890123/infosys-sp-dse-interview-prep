// LC 109 Convert Sorted List to Binary Search Tree
#include <bits/stdc++.h>
using namespace std;
struct ListNode {
    int val;
    ListNode *next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode *next) : val(x), next(next) {}
};
struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
};
class Solution {
    ListNode* cur;                                 // next list node to place (in-order position)
    // build a balanced BST from list positions [l, r]; nodes are created in in-order sequence
    TreeNode* build(int l, int r) {
        if (l > r) return nullptr;
        int mid = (l + r + 1) / 2;                 // middle position becomes the root
        TreeNode* leftTree = build(l, mid - 1);    // left subtree consumes the smaller values first
        TreeNode* root = new TreeNode(cur->val);
        cur = cur->next;
        root->left = leftTree;
        root->right = build(mid + 1, r);
        return root;
    }
public:
    TreeNode* sortedListToBST(ListNode* head) {
        int n = 0;
        for (ListNode* p = head; p; p = p->next) n++;
        cur = head;
        return build(0, n - 1);
    }
};
// ---- tests ----
ListNode* buildList(const vector<int>& v) { ListNode d; ListNode* t = &d; for (int x : v) { t->next = new ListNode(x); t = t->next; } return d.next; }
string serialize(TreeNode* root) {           // LeetCode level order with trailing nulls removed
    vector<string> out; queue<TreeNode*> q; q.push(root);
    if (!root) return "[]";
    while (!q.empty()) { TreeNode* u = q.front(); q.pop(); if (!u) { out.push_back("null"); continue; } out.push_back(to_string(u->val)); q.push(u->left); q.push(u->right); }
    while (!out.empty() && out.back() == "null") out.pop_back();
    string s = "["; for (size_t i = 0; i < out.size(); i++) s += (i ? "," : "") + out[i]; return s + "]";
}
int height(TreeNode* t, bool& bal) { if (!t) return 0; int a = height(t->left, bal), b = height(t->right, bal); if (abs(a - b) > 1) bal = false; return max(a, b) + 1; }
void inorder(TreeNode* t, vector<int>& v) { if (!t) return; inorder(t->left, v); v.push_back(t->val); inorder(t->right, v); }
int main() {
    bool ok = true;
    if (serialize(Solution().sortedListToBST(buildList({-10,-3,0,5,9}))) != "[0,-3,9,-10,null,5]") ok = false;
    if (serialize(Solution().sortedListToBST(buildList({}))) != "[]") ok = false;
    mt19937 rng(167);
    for (int it = 0; it < 300 && ok; it++) {       // any height-balanced BST is accepted: check validity
        int n = rng() % 40; vector<int> v(n); for (auto &x : v) x = (int)(rng() % 200) - 100; sort(v.begin(), v.end());
        TreeNode* t = Solution().sortedListToBST(buildList(v));
        bool bal = true; height(t, bal); vector<int> in; inorder(t, in);
        if (!bal || in != v) { ok = false; cout << "invalid tree\n"; }
    }
    cout << (ok ? "OK 109" : "FAIL 109") << "\n";
}
