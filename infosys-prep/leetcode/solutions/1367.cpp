// LC 1367 Linked List in Binary Tree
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
public:
    // Does the list starting at h match a downward path starting exactly at t?
    bool matchFrom(ListNode* h, TreeNode* t) {
        if (!h) return true;                  // whole list matched
        if (!t || t->val != h->val) return false;
        return matchFrom(h->next, t->left) || matchFrom(h->next, t->right);
    }
    bool isSubPath(ListNode* head, TreeNode* root) {
        if (!root) return false;
        // try every tree node as the start of the path
        return matchFrom(head, root) || isSubPath(head, root->left) || isSubPath(head, root->right);
    }
};
// ---- tests ----
TreeNode* build(const vector<int>& a) { // level order, -1 = null
    if (a.empty() || a[0] == -1) return nullptr;
    TreeNode* r = new TreeNode(a[0]); queue<TreeNode*> q; q.push(r); size_t i = 1;
    while (!q.empty() && i < a.size()) { TreeNode* c = q.front(); q.pop();
        if (i < a.size() && a[i] != -1) { c->left = new TreeNode(a[i]); q.push(c->left); } i++;
        if (i < a.size() && a[i] != -1) { c->right = new TreeNode(a[i]); q.push(c->right); } i++; }
    return r;
}
ListNode* mk(const vector<int>& a) { ListNode* h = nullptr; for (int i = a.size() - 1; i >= 0; i--) h = new ListNode(a[i], h); return h; }
bool brute(const vector<int>& L, TreeNode* t, vector<int>& path) { // is L a suffix of some root-to-node path?
    if (!t) return false;
    path.push_back(t->val);
    bool r = path.size() >= L.size() && equal(L.begin(), L.end(), path.end() - L.size());
    r = r || brute(L, t->left, path) || brute(L, t->right, path);
    path.pop_back(); return r;
}
int main() {
    bool ok = true;
    const int N = -1;
    vector<int> tr = {1,4,4,N,2,2,N,1,N,6,8,N,N,N,N,1,3};
    TreeNode* root = build(tr);
    if (Solution().isSubPath(mk({4,2,8}), root) != true) { ok = false; cout << "FAIL 1367 ex1\n"; }
    if (Solution().isSubPath(mk({1,4,2,6}), root) != true) { ok = false; cout << "FAIL 1367 ex2\n"; }
    if (Solution().isSubPath(mk({1,4,2,6,8}), root) != false) { ok = false; cout << "FAIL 1367 ex3\n"; }
    mt19937 rng(15);
    for (int t = 0; t < 400; t++) {
        int sz = rng() % 15 + 1; vector<int> a(sz); for (auto& x : a) x = (rng() % 4 == 0) ? -1 : int(rng() % 3 + 1); a[0] = rng() % 3 + 1;
        int ls = rng() % 4 + 1; vector<int> L(ls); for (auto& x : L) x = rng() % 3 + 1;
        TreeNode* r = build(a); vector<int> p;
        if (Solution().isSubPath(mk(L), r) != brute(L, r, p)) { ok = false; cout << "FAIL 1367 brute\n"; break; }
    }
    if (ok) cout << "OK 1367\n";
}
