// LC 508 Most Frequent Subtree Sum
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
    unordered_map<long long, int> freq;     // subtree sum -> how many subtrees have it
    int best = 0;
    long long sum(TreeNode* node) {          // post-order: children first
        if (!node) return 0;
        long long s = node->val + sum(node->left) + sum(node->right);
        best = max(best, ++freq[s]);
        return s;
    }
public:
    vector<int> findFrequentTreeSum(TreeNode* root) {
        freq.clear(); best = 0;
        sum(root);
        vector<int> res;
        for (auto &p : freq) if (p.second == best) res.push_back((int)p.first);
        return res;
    }
};
// ---- tests ----
const int NUL = INT_MIN;
TreeNode* build(const vector<int>& a) {              // LeetCode level-order format
    if (a.empty() || a[0] == NUL) return nullptr;
    TreeNode* root = new TreeNode(a[0]); queue<TreeNode*> q; q.push(root); size_t i = 1;
    while (!q.empty() && i < a.size()) {
        TreeNode* t = q.front(); q.pop();
        if (i < a.size() && a[i] != NUL) { t->left = new TreeNode(a[i]); q.push(t->left); }
        i++;
        if (i < a.size() && a[i] != NUL) { t->right = new TreeNode(a[i]); q.push(t->right); }
        i++;
    }
    return root;
}
string ser(TreeNode* t) { return t ? "(" + to_string(t->val) + ser(t->left) + ser(t->right) + ")" : "#"; }
vector<TreeNode*> randomTree(mt19937& rng, int n, int lo, int hi, bool distinctVals) {   // nodes[0] is the root
    vector<int> vals(n);
    if (distinctVals) { vector<int> pool(hi - lo + 1); iota(pool.begin(), pool.end(), lo); shuffle(pool.begin(), pool.end(), rng); for (int i = 0; i < n; i++) vals[i] = pool[i]; }
    else for (auto &v : vals) v = lo + (int)(rng() % (hi - lo + 1));
    vector<TreeNode*> nodes{new TreeNode(vals[0])};
    for (int v = 1; v < n; v++)
        while (true) {
            TreeNode* p = nodes[rng() % nodes.size()]; TreeNode*& slot = rng() % 2 ? p->left : p->right;
            if (!slot) { slot = new TreeNode(vals[v]); nodes.push_back(slot); break; }
        }
    return nodes;
}
long long naive(TreeNode* t) { return t ? t->val + naive(t->left) + naive(t->right) : 0; }
vector<int> brute(const vector<TreeNode*>& nodes) {
    map<long long, int> f; for (auto t : nodes) f[naive(t)]++;
    int b = 0; for (auto &p : f) b = max(b, p.second);
    vector<int> r; for (auto &p : f) if (p.second == b) r.push_back((int)p.first);
    return r;
}
vector<int> sorted(vector<int> v) { sort(v.begin(), v.end()); return v; }
int main() {
    bool ok = true;
    ok &= sorted(Solution().findFrequentTreeSum(build({5,2,-3}))) == sorted({2,-3,4});
    ok &= sorted(Solution().findFrequentTreeSum(build({5,2,-5}))) == sorted({2});
    if (!ok) cout << "FAIL 508 example\n";
    mt19937 rng(47);
    for (int it = 0; it < 400 && ok; it++) {
        auto nodes = randomTree(rng, 1 + rng() % 12, -4, 4, false);
        if (sorted(Solution().findFrequentTreeSum(nodes[0])) != brute(nodes)) { ok = false; cout << "FAIL 508 brute\n"; }
    }
    if (ok) cout << "OK 508\n";
}
