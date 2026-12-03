// LC 894 All Possible Full Binary Trees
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
    unordered_map<int, vector<TreeNode*>> memo;   // n -> all full trees with n nodes (subtrees are shared)
public:
    vector<TreeNode*> allPossibleFBT(int n) {
        if (n % 2 == 0) return {};                // a full binary tree always has an odd node count
        if (n == 1) return {new TreeNode(0)};
        if (memo.count(n)) return memo[n];
        vector<TreeNode*> res;
        for (int l = 1; l < n - 1; l += 2) {      // left gets l nodes, right gets n-1-l (both odd)
            for (TreeNode* L : allPossibleFBT(l))
                for (TreeNode* R : allPossibleFBT(n - 1 - l))
                    res.push_back(new TreeNode(0, L, R));
        }
        return memo[n] = res;
    }
};
// ---- tests ----
string ser(TreeNode* r) {   // LeetCode level order, trailing nulls removed
    vector<string> out; queue<TreeNode*> q; q.push(r);
    while (!q.empty()) { TreeNode* t = q.front(); q.pop(); if (!t) { out.push_back("null"); continue; } out.push_back(to_string(t->val)); q.push(t->left); q.push(t->right); }
    while (!out.empty() && out.back() == "null") out.pop_back();
    string s = "["; for (size_t i = 0; i < out.size(); i++) s += (i ? "," : "") + out[i]; return s + "]";
}
int main() {
    bool ok = true;
    {
        multiset<string> got; for (auto t : Solution().allPossibleFBT(7)) got.insert(ser(t));
        multiset<string> exp{"[0,0,0,null,null,0,0,null,null,0,0]","[0,0,0,null,null,0,0,0,0]","[0,0,0,0,0,0,0]","[0,0,0,0,0,null,null,null,null,0,0]","[0,0,0,0,0,null,null,0,0]"};
        ok &= got == exp;
    }
    { auto v = Solution().allPossibleFBT(3); ok &= v.size() == 1 && ser(v[0]) == "[0,0,0]"; }
    // counts must be Catalan numbers C((n-1)/2) and all distinct
    long long cat[11] = {1,1,2,5,14,42,132,429,1430,4862,16796};
    for (int n = 1; n <= 20 && ok; n++) {
        auto v = Solution().allPossibleFBT(n);
        if (n % 2 == 0) { ok &= v.empty(); continue; }
        set<string> s; for (auto t : v) s.insert(ser(t));
        ok &= (long long)v.size() == cat[(n - 1) / 2] && s.size() == v.size();
    }
    cout << (ok ? "OK 894" : "FAIL 894") << "\n";
}
