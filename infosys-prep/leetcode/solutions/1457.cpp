// LC 1457 Pseudo-Palindromic Paths in a Binary Tree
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
    int pseudoPalindromicPaths (TreeNode* root) {
        // bit d of mask = parity of how many times digit d appears on the path so far
        int ans = 0;
        vector<pair<TreeNode*, int>> st{{root, 0}};    // explicit stack: tree can be 1e5 deep
        while (!st.empty()) {
            auto [node, mask] = st.back(); st.pop_back();
            mask ^= 1 << node->val;
            if (!node->left && !node->right) {
                if ((mask & (mask - 1)) == 0) ans++;   // at most one digit with odd count
                continue;
            }
            if (node->left) st.push_back({node->left, mask});
            if (node->right) st.push_back({node->right, mask});
        }
        return ans;
    }
};
// ---- tests ----
const int NUL = INT_MIN;
TreeNode* build(const vector<int>& v) {
    if (v.empty() || v[0] == NUL) return nullptr;
    TreeNode* root = new TreeNode(v[0]);
    queue<TreeNode*> q; q.push(root);
    size_t i = 1;
    while (!q.empty() && i < v.size()) {
        TreeNode* c = q.front(); q.pop();
        if (i < v.size() && v[i] != NUL) { c->left = new TreeNode(v[i]); q.push(c->left); } i++;
        if (i < v.size() && v[i] != NUL) { c->right = new TreeNode(v[i]); q.push(c->right); } i++;
    }
    return root;
}
int brute(TreeNode* n, vector<int>& cnt) {
    cnt[n->val]++;
    int r = 0;
    if (!n->left && !n->right) {
        int odd = 0; for (int c : cnt) odd += c % 2;
        r = odd <= 1;
    } else {
        if (n->left) r += brute(n->left, cnt);
        if (n->right) r += brute(n->right, cnt);
    }
    cnt[n->val]--;
    return r;
}
int main() {
    bool ok = true;
    auto chk = [&](vector<int> v, int want, const char* tag) {
        int r = Solution().pseudoPalindromicPaths(build(v));
        if (r != want) { ok = false; cout << "FAIL 1457 " << tag << " got " << r << "\n"; }
    };
    chk({2,3,1,3,1,NUL,1}, 2, "ex1");
    chk({2,1,1,1,3,NUL,NUL,NUL,NUL,NUL,1}, 1, "ex2");
    chk({9}, 1, "ex3");
    mt19937 rng(17);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 20;
        vector<int> v(n);
        for (int i = 0; i < n; i++) v[i] = (i > 0 && rng() % 4 == 0) ? NUL : 1 + rng() % 3;
        TreeNode* r = build(v);
        vector<int> cnt(10, 0);
        chk(v, brute(r, cnt), "brute");
    }
    cout << (ok ? "OK 1457" : "FAIL 1457") << "\n";
}
