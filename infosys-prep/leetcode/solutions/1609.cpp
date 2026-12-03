// LC 1609 Even Odd Tree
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
    bool isEvenOddTree(TreeNode* root) {
        queue<TreeNode*> q; q.push(root);
        for (int level = 0; !q.empty(); level++) {
            bool even = level % 2 == 0;
            int prev = even ? INT_MIN : INT_MAX;
            for (int sz = q.size(); sz > 0; sz--) {
                TreeNode* u = q.front(); q.pop();
                int v = u->val;
                if (even && (v % 2 == 0 || v <= prev)) return false;    // even level: odd values, strictly increasing
                if (!even && (v % 2 == 1 || v >= prev)) return false;   // odd level: even values, strictly decreasing
                prev = v;
                if (u->left) q.push(u->left);
                if (u->right) q.push(u->right);
            }
        }
        return true;
    }
};
// ---- tests ----
const int NUL = INT_MIN;
TreeNode* build(vector<int> v) {   // LeetCode level-order format, NUL = null
    if (v.empty() || v[0] == NUL) return nullptr;
    TreeNode* root = new TreeNode(v[0]); queue<TreeNode*> q; q.push(root); size_t i = 1;
    while (!q.empty() && i < v.size()) { TreeNode* u = q.front(); q.pop();
        if (i < v.size() && v[i] != NUL) { u->left = new TreeNode(v[i]); q.push(u->left); } i++;
        if (i < v.size() && v[i] != NUL) { u->right = new TreeNode(v[i]); q.push(u->right); } i++; }
    return root;
}
vector<int> ser(TreeNode* root) {   // back to level-order, trailing nulls removed
    vector<int> r; queue<TreeNode*> q; q.push(root);
    while (!q.empty()) { TreeNode* u = q.front(); q.pop(); if (!u) { r.push_back(NUL); continue; } r.push_back(u->val); q.push(u->left); q.push(u->right); }
    while (!r.empty() && r.back() == NUL) r.pop_back();
    return r;
}
TreeNode* randTree(mt19937& rng, int n, int lo, int hi) {   // random shape, values in [lo,hi]
    if (n == 0) return nullptr;
    int L = rng() % n; TreeNode* t = new TreeNode(lo + (int)(rng() % (hi - lo + 1)));
    t->left = randTree(rng, L, lo, hi); t->right = randTree(rng, n - 1 - L, lo, hi); return t;
}
int main() {
    bool ok = true;
    auto chk = [&](vector<int> v, bool exp) { bool r = Solution().isEvenOddTree(build(v)); if (r != exp) { ok = false; printf("FAIL 1609 got %d exp %d\n", r, exp); } };
    chk({1,10,4,3,NUL,7,9,12,8,6,NUL,NUL,2}, true); chk({5,4,2,3,3,7}, false); chk({5,9,1,3,5,7}, false);
    chk({1}, true); chk({2}, false); chk({11,8,6,1,3,9,11,30,20,18,16,12,10,4,2,17}, true);
    if (ok) puts("OK 1609");
}
