// LC 1161 Maximum Level Sum of a Binary Tree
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
    int maxLevelSum(TreeNode* root) {
        queue<TreeNode*> q; q.push(root);
        long long best = LLONG_MIN; int bestLevel = 1, level = 0;
        while (!q.empty()) {
            level++;
            long long sum = 0;
            for (int sz = q.size(); sz > 0; sz--) {      // process exactly one level
                TreeNode* u = q.front(); q.pop();
                sum += u->val;
                if (u->left) q.push(u->left);
                if (u->right) q.push(u->right);
            }
            if (sum > best) { best = sum; bestLevel = level; }   // strict > keeps the smallest level
        }
        return bestLevel;
    }
};
// ---- tests ----
const int NUL = INT_MIN;
TreeNode* build(vector<int> v) {   // LeetCode level-order format
    if (v.empty() || v[0] == NUL) return nullptr;
    TreeNode* root = new TreeNode(v[0]); queue<TreeNode*> q; q.push(root); size_t i = 1;
    while (!q.empty() && i < v.size()) { TreeNode* u = q.front(); q.pop();
        if (i < v.size() && v[i] != NUL) { u->left = new TreeNode(v[i]); q.push(u->left); } i++;
        if (i < v.size() && v[i] != NUL) { u->right = new TreeNode(v[i]); q.push(u->right); } i++; }
    return root;
}
int main() {
    bool ok = true;
    auto chk = [&](vector<int> v, int exp) { int r = Solution().maxLevelSum(build(v)); if (r != exp) { ok = false; printf("FAIL 1161 got %d exp %d\n", r, exp); } };
    chk({1,7,0,7,-8,NUL,NUL}, 2); chk({989,NUL,10250,98693,-89388,NUL,NUL,NUL,-32127}, 2);
    if (ok) puts("OK 1161");
}
