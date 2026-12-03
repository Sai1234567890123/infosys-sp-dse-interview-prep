// LC 427 Construct Quad Tree
#include <bits/stdc++.h>
using namespace std;
class Node {
public:
    bool val;
    bool isLeaf;
    Node* topLeft;
    Node* topRight;
    Node* bottomLeft;
    Node* bottomRight;
    
    Node() {
        val = false;
        isLeaf = false;
        topLeft = NULL;
        topRight = NULL;
        bottomLeft = NULL;
        bottomRight = NULL;
    }
    
    Node(bool _val, bool _isLeaf) {
        val = _val;
        isLeaf = _isLeaf;
        topLeft = NULL;
        topRight = NULL;
        bottomLeft = NULL;
        bottomRight = NULL;
    }
    
    Node(bool _val, bool _isLeaf, Node* _topLeft, Node* _topRight, Node* _bottomLeft, Node* _bottomRight) {
        val = _val;
        isLeaf = _isLeaf;
        topLeft = _topLeft;
        topRight = _topRight;
        bottomLeft = _bottomLeft;
        bottomRight = _bottomRight;
    }
};
class Solution {
    Node* build(vector<vector<int>>& g, int r, int c, int size) {
        if (size == 1) return new Node(g[r][c] == 1, true);
        int h = size / 2;
        Node* tl = build(g, r, c, h);
        Node* tr = build(g, r, c + h, h);
        Node* bl = build(g, r + h, c, h);
        Node* br = build(g, r + h, c + h, h);
        // four leaves with the same value -> this whole square is uniform, merge into one leaf
        if (tl->isLeaf && tr->isLeaf && bl->isLeaf && br->isLeaf &&
            tl->val == tr->val && tr->val == bl->val && bl->val == br->val) {
            bool v = tl->val;
            delete tl; delete tr; delete bl; delete br;
            return new Node(v, true);
        }
        return new Node(true, false, tl, tr, bl, br);   // internal node (val may be anything)
    }
public:
    Node* construct(vector<vector<int>>& grid) {
        return build(grid, 0, 0, grid.size());
    }
};
// ---- tests ----
string ser(Node* root) {   // LeetCode level-order format; internal node val written as * (any value accepted)
    vector<string> out; queue<Node*> q; q.push(root);
    while (!q.empty()) {
        Node* x = q.front(); q.pop();
        if (!x) { out.push_back("null"); continue; }
        out.push_back(x->isLeaf ? string("[1,") + (x->val ? "1]" : "0]") : "[0,*]");
        if (!x->isLeaf) { q.push(x->topLeft); q.push(x->topRight); q.push(x->bottomLeft); q.push(x->bottomRight); }
        else { q.push(nullptr); q.push(nullptr); q.push(nullptr); q.push(nullptr); }
    }
    while (!out.empty() && out.back() == "null") out.pop_back();
    string s; for (auto &t : out) s += t + ","; return s;
}
Node* naive(vector<vector<int>>& g, int r, int c, int n) {   // check uniform first, recurse otherwise
    bool same = true; for (int i = r; i < r + n; i++) for (int j = c; j < c + n; j++) same &= g[i][j] == g[r][c];
    if (same) return new Node(g[r][c] == 1, true);
    int h = n / 2;
    return new Node(true, false, naive(g, r, c, h), naive(g, r, c + h, h), naive(g, r + h, c, h), naive(g, r + h, c + h, h));
}
int main() {
    bool ok = true;
    vector<vector<int>> g1{{0,1},{1,0}};
    ok &= ser(Solution().construct(g1)) == "[0,*],[1,0],[1,1],[1,1],[1,0],";
    vector<vector<int>> g2{{1,1,1,1,0,0,0,0},{1,1,1,1,0,0,0,0},{1,1,1,1,1,1,1,1},{1,1,1,1,1,1,1,1},{1,1,1,1,0,0,0,0},{1,1,1,1,0,0,0,0},{1,1,1,1,0,0,0,0},{1,1,1,1,0,0,0,0}};
    ok &= ser(Solution().construct(g2)) == "[0,*],[1,1],[0,*],[1,1],[1,0],null,null,null,null,[1,0],[1,0],[1,1],[1,1],";
    mt19937 rng(2);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 1 << (rng() % 4); int p = rng() % 10;
        vector<vector<int>> g(n, vector<int>(n)); for (auto &r : g) for (auto &x : r) x = (int)(rng() % 10) < p;
        if (ser(Solution().construct(g)) != ser(naive(g, 0, 0, n))) ok = false;
    }
    cout << (ok ? "OK 427" : "FAIL 427") << "\n";
}
