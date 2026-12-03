// LC 1145 Binary Tree Coloring Game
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
    int x, leftSize = 0, rightSize = 0;
    int count(TreeNode* node) {          // subtree size; remembers the sizes of x's children
        if (!node) return 0;
        int L = count(node->left), R = count(node->right);
        if (node->val == x) { leftSize = L; rightSize = R; }
        return L + R + 1;
    }
public:
    bool btreeGameWinningMove(TreeNode* root, int n, int x) {
        this->x = x;
        count(root);
        int parentSide = n - leftSize - rightSize - 1;
        // blue picks a neighbour of x and walls off that whole region (left child, right child, or parent)
        int best = max({leftSize, rightSize, parentSide});
        return best > n / 2;               // blue wins with a strict majority
    }
};
// ---- tests ----
const int NUL = INT_MIN;
TreeNode* build(const vector<int>& v) {          // LeetCode level-order, NUL = null
    if (v.empty() || v[0] == NUL) return nullptr;
    TreeNode* root = new TreeNode(v[0]); queue<TreeNode*> q; q.push(root); size_t i = 1;
    while (!q.empty() && i < v.size()) {
        TreeNode* t = q.front(); q.pop();
        if (i < v.size() && v[i] != NUL) { t->left = new TreeNode(v[i]); q.push(t->left); } i++;
        if (i < v.size() && v[i] != NUL) { t->right = new TreeNode(v[i]); q.push(t->right); } i++;
    }
    return root;
}
vector<TreeNode*> randomTree(int n, mt19937& rng) {   // random shape, nodes[0] is root
    vector<TreeNode*> nodes{new TreeNode(0)};
    while ((int)nodes.size() < n) {
        TreeNode* p = nodes[rng() % nodes.size()];
        TreeNode* c = new TreeNode(0);
        if (rng() % 2) { if (!p->left) { p->left = c; nodes.push_back(c); } else delete c; }
        else { if (!p->right) { p->right = c; nodes.push_back(c); } else delete c; }
    }
    return nodes;
}
// exact minimax of the game on tiny trees
int N; vector<vector<int>> adj; map<tuple<vector<int>,int,int>, bool> memo;
bool blueWins(vector<int>& col, int turn, int passed) {   // col: 0 none, 1 red, 2 blue; turn 1 red, 2 blue
    auto key = make_tuple(col, turn, passed);
    auto it = memo.find(key); if (it != memo.end()) return it->second;
    vector<int> mv;
    for (int u = 0; u < N; u++) if (col[u] == turn) for (int v : adj[u]) if (!col[v]) mv.push_back(v);
    sort(mv.begin(), mv.end()); mv.erase(unique(mv.begin(), mv.end()), mv.end());
    bool res;
    if (mv.empty()) {
        if (passed) { int r = count(col.begin(), col.end(), 1), b = count(col.begin(), col.end(), 2); res = b > r; }
        else res = blueWins(col, 3 - turn, 1);
    } else {
        res = (turn == 1);                 // red wants false, blue wants true
        for (int v : mv) {
            col[v] = turn; bool r = blueWins(col, 3 - turn, 0); col[v] = 0;
            if (turn == 2 && r) { res = true; break; }
            if (turn == 1 && !r) { res = false; break; }
        }
    }
    return memo[key] = res;
}
bool brute(vector<TreeNode*>& nodes, int x) {
    N = nodes.size(); adj.assign(N, {}); memo.clear();
    map<TreeNode*, int> id; for (int i = 0; i < N; i++) id[nodes[i]] = i;
    for (int i = 0; i < N; i++) for (TreeNode* c : {nodes[i]->left, nodes[i]->right}) if (c) { adj[i].push_back(id[c]); adj[id[c]].push_back(i); }
    int xi = -1; for (int i = 0; i < N; i++) if (nodes[i]->val == x) xi = i;
    for (int y = 0; y < N; y++) if (y != xi) {
        vector<int> col(N, 0); col[xi] = 1; col[y] = 2;
        if (blueWins(col, 1, 0)) return true;
    }
    return false;
}
int main() {
    bool ok = true;
    ok &= Solution().btreeGameWinningMove(build({1,2,3,4,5,6,7,8,9,10,11}), 11, 3) == true;
    ok &= Solution().btreeGameWinningMove(build({1,2,3}), 3, 1) == false;
    mt19937 rng(47);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 2 * (rng() % 5) + 1; auto nodes = randomTree(n, rng);
        vector<int> vals(n); iota(vals.begin(), vals.end(), 1); shuffle(vals.begin(), vals.end(), rng);
        for (int i = 0; i < n; i++) nodes[i]->val = vals[i];
        int x = 1 + rng() % n;
        if (Solution().btreeGameWinningMove(nodes[0], n, x) != brute(nodes, x)) { ok = false; cout << "FAIL 1145 case\n"; }
    }
    cout << (ok ? "OK 1145" : "FAIL 1145") << "\n";
}
