// LC 2471 Minimum Number of Operations to Sort a Binary Tree by Level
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
    // min swaps to sort distinct values = size - number of cycles of the permutation
    int minSwaps(const vector<int>& a) {
        int n = a.size();
        vector<int> idx(n);
        iota(idx.begin(), idx.end(), 0);
        sort(idx.begin(), idx.end(), [&](int x, int y) { return a[x] < a[y]; });  // idx[i] = where the i-th smallest sits now
        vector<bool> seen(n, false);
        int swaps = 0;
        for (int i = 0; i < n; i++) {
            int len = 0;
            for (int j = i; !seen[j]; j = idx[j]) { seen[j] = true; len++; }
            if (len > 0) swaps += len - 1;   // a cycle of length L needs L-1 swaps
        }
        return swaps;
    }
public:
    int minimumOperations(TreeNode* root) {
        int ops = 0;
        queue<TreeNode*> q;
        q.push(root);
        while (!q.empty()) {                 // BFS one level at a time
            int sz = q.size();
            vector<int> level;
            for (int i = 0; i < sz; i++) {
                TreeNode* node = q.front(); q.pop();
                level.push_back(node->val);
                if (node->left) q.push(node->left);
                if (node->right) q.push(node->right);
            }
            ops += minSwaps(level);
        }
        return ops;
    }
};
// ---- tests ----
TreeNode* build(const string& s) {   // LeetCode level-order string -> tree
    vector<string> tok; string cur;
    for (char c : s) {
        if (c == '[' || c == ']' || c == ' ') continue;
        if (c == ',') { tok.push_back(cur); cur.clear(); } else cur += c;
    }
    if (!cur.empty()) tok.push_back(cur);
    if (tok.empty() || tok[0] == "null") return nullptr;
    TreeNode* root = new TreeNode(stoi(tok[0]));
    queue<TreeNode*> q; q.push(root); size_t i = 1;
    while (!q.empty() && i < tok.size()) {
        TreeNode* n = q.front(); q.pop();
        if (i < tok.size() && tok[i] != "null") { n->left = new TreeNode(stoi(tok[i])); q.push(n->left); } i++;
        if (i < tok.size() && tok[i] != "null") { n->right = new TreeNode(stoi(tok[i])); q.push(n->right); } i++;
    }
    return root;
}
string ser(TreeNode* root) {         // tree -> LeetCode level-order string
    vector<string> out; queue<TreeNode*> q; q.push(root);
    while (!q.empty()) {
        TreeNode* n = q.front(); q.pop();
        if (!n) { out.push_back("null"); continue; }
        out.push_back(to_string(n->val)); q.push(n->left); q.push(n->right);
    }
    while (!out.empty() && out.back() == "null") out.pop_back();
    string s = "[";
    for (size_t i = 0; i < out.size(); i++) { if (i) s += ","; s += out[i]; }
    return s + "]";
}
TreeNode* randTree(mt19937& rng, const vector<int>& vals) {  // random shape, given values
    vector<TreeNode*> nodes{new TreeNode(vals[0])};
    for (size_t i = 1; i < vals.size(); i++) {
        while (true) {
            TreeNode* p = nodes[rng() % nodes.size()];
            TreeNode*& slot = (rng() % 2) ? p->left : p->right;
            if (!slot) { slot = new TreeNode(vals[i]); nodes.push_back(slot); break; }
        }
    }
    return nodes[0];
}
int bruteSwaps(vector<int> a) {      // BFS over arrangements
    vector<int> goal = a; sort(goal.begin(), goal.end());
    map<vector<int>, int> dist; queue<vector<int>> q; dist[a] = 0; q.push(a);
    while (!q.empty()) {
        auto v = q.front(); q.pop();
        if (v == goal) return dist[v];
        for (size_t i = 0; i < v.size(); i++) for (size_t j = i + 1; j < v.size(); j++) {
            auto w = v; swap(w[i], w[j]);
            if (!dist.count(w)) { dist[w] = dist[v] + 1; q.push(w); }
        }
    }
    return -1;
}
int main() {
    bool ok = true;
    ok &= Solution().minimumOperations(build("[1,4,3,7,6,8,5,null,null,null,null,9,null,10]")) == 3;
    ok &= Solution().minimumOperations(build("[1,3,2,7,6,5,4]")) == 3;
    ok &= Solution().minimumOperations(build("[1,2,3,4,5,6]")) == 0;
    mt19937 rng(3);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 1 + rng() % 14;
        vector<int> vals(50); iota(vals.begin(), vals.end(), 1); shuffle(vals.begin(), vals.end(), rng); vals.resize(n);
        TreeNode* r = randTree(rng, vals);
        int want = 0; queue<TreeNode*> q; q.push(r);
        bool small = true;
        while (!q.empty()) {
            int sz = q.size(); vector<int> lv;
            for (int i = 0; i < sz; i++) { auto x = q.front(); q.pop(); lv.push_back(x->val); if (x->left) q.push(x->left); if (x->right) q.push(x->right); }
            if (lv.size() > 7) { small = false; break; }
            want += bruteSwaps(lv);
        }
        if (small && Solution().minimumOperations(r) != want) ok = false;
    }
    cout << (ok ? "OK 2471" : "FAIL 2471") << "\n";
}
