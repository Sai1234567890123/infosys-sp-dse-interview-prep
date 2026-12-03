// LC 437 Path Sum III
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
    int pathSum(TreeNode* root, int targetSum) {
        cnt.clear();
        cnt[0] = 1;                     // empty prefix (path starting at the root)
        target = targetSum;
        return dfs(root, 0);
    }
private:
    unordered_map<long long, int> cnt;  // prefix sums on the current root->node path
    long long target;
    int dfs(TreeNode* t, long long sum) {
        if (!t) return 0;
        sum += t->val;
        int res = cnt.count(sum - target) ? cnt[sum - target] : 0;   // paths ending at t
        cnt[sum]++;
        res += dfs(t->left, sum) + dfs(t->right, sum);
        cnt[sum]--;                     // backtrack: leave this branch
        return res;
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
int brute(TreeNode* t, long long tg) {   // start at every node, walk down
    if (!t) return 0;
    function<int(TreeNode*, long long)> down = [&](TreeNode* u, long long s) -> int { if (!u) return 0; s += u->val; return (s == tg) + down(u->left, s) + down(u->right, s); };
    return down(t, 0) + brute(t->left, tg) + brute(t->right, tg);
}
int main() {
    bool ok = true;
    auto chk = [&](TreeNode* t, int tg, int exp) { int r = Solution().pathSum(t, tg); if (r != exp) { ok = false; printf("FAIL 437 got %d exp %d\n", r, exp); } };
    chk(build({10,5,-3,3,2,NUL,11,3,-2,NUL,1}), 8, 3); chk(build({5,4,8,11,NUL,13,4,7,2,NUL,NUL,5,1}), 22, 3);
    chk(build({1000000000,1000000000,NUL,294967296,NUL,1000000000,NUL,1000000000,NUL,1000000000}), 0, 0);
    mt19937 rng(10);
    for (int t = 0; t < 400; t++) { TreeNode* r = randTree(rng, rng() % 12, -3, 3); int tg = (int)(rng() % 7) - 3; chk(r, tg, brute(r, tg)); }
    if (ok) puts("OK 437");
}
