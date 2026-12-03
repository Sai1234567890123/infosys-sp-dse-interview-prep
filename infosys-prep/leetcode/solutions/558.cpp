// LC 558 Logical OR of Two Binary Grids Represented as Quad-Trees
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
public:
    // (LeetCode names this method "intersect", but it computes the OR)
    Node* intersect(Node* quadTree1, Node* quadTree2) {
        // a leaf covers its whole square with one value:
        // all 1s -> OR is all 1s; all 0s -> OR is just the other tree
        if (quadTree1->isLeaf) return quadTree1->val ? new Node(true, true) : quadTree2;
        if (quadTree2->isLeaf) return quadTree2->val ? new Node(true, true) : quadTree1;
        Node* tl = intersect(quadTree1->topLeft, quadTree2->topLeft);
        Node* tr = intersect(quadTree1->topRight, quadTree2->topRight);
        Node* bl = intersect(quadTree1->bottomLeft, quadTree2->bottomLeft);
        Node* br = intersect(quadTree1->bottomRight, quadTree2->bottomRight);
        // four equal leaves must be merged back into one leaf to keep the tree valid
        if (tl->isLeaf && tr->isLeaf && bl->isLeaf && br->isLeaf &&
            tl->val == tr->val && tr->val == bl->val && bl->val == br->val)
            return new Node(tl->val, true);
        return new Node(false, false, tl, tr, bl, br);
    }
};
// ---- tests ----
Node* fromGrid(const vector<vector<int>>& g, int r, int c, int sz) {   // canonical quad tree of a square
    bool same = true;
    for (int i = r; i < r + sz; i++) for (int j = c; j < c + sz; j++) if (g[i][j] != g[r][c]) same = false;
    if (same) return new Node(g[r][c], true);
    int h = sz / 2;
    return new Node(false, false, fromGrid(g, r, c, h), fromGrid(g, r, c + h, h), fromGrid(g, r + h, c, h), fromGrid(g, r + h, c + h, h));
}
Node* deser(const vector<optional<pair<int,int>>>& v) {   // level-order [isLeaf, val]; every node owns 4 child slots
    Node* root = new Node(v[0]->second, v[0]->first); queue<Node*> q; q.push(root); size_t i = 1;
    while (!q.empty() && i < v.size()) {
        Node* t = q.front(); q.pop();
        Node** kids[4] = {&t->topLeft, &t->topRight, &t->bottomLeft, &t->bottomRight};
        for (int k = 0; k < 4 && i < v.size(); k++, i++) if (v[i]) { *kids[k] = new Node(v[i]->second, v[i]->first); q.push(*kids[k]); }
    }
    return root;
}
string shape(Node* t) {   // structure + leaf values (internal node val is free, so ignore it)
    if (t->isLeaf) return t->val ? "1" : "0";
    return "(" + shape(t->topLeft) + shape(t->topRight) + shape(t->bottomLeft) + shape(t->bottomRight) + ")";
}
int main() {
    bool ok = true;
    using P = optional<pair<int,int>>;
    {
        vector<P> a{P({0,1}),P({1,1}),P({1,1}),P({1,0}),P({1,0})};
        vector<P> b{P({0,1}),P({1,1}),P({0,1}),P({1,1}),P({1,0}),nullopt,nullopt,nullopt,nullopt,P({1,0}),P({1,0}),P({1,1}),P({1,1})};
        vector<P> want{P({0,0}),P({1,1}),P({1,1}),P({1,1}),P({1,0})};
        ok &= shape(Solution().intersect(deser(a), deser(b))) == shape(deser(want));
    }
    { vector<P> a{P({1,0})}; ok &= shape(Solution().intersect(deser(a), deser(a))) == "0"; }
    mt19937 rng(109);
    for (int it = 0; it < 300 && ok; it++) {
        int sz = 1 << (rng() % 4); vector<vector<int>> g1(sz, vector<int>(sz)), g2 = g1, g3 = g1;
        int p1 = rng() % 100, p2 = rng() % 100;
        for (int i = 0; i < sz; i++) for (int j = 0; j < sz; j++) { g1[i][j] = (int)(rng() % 100) < p1; g2[i][j] = (int)(rng() % 100) < p2; g3[i][j] = g1[i][j] | g2[i][j]; }
        if (shape(Solution().intersect(fromGrid(g1, 0, 0, sz), fromGrid(g2, 0, 0, sz))) != shape(fromGrid(g3, 0, 0, sz))) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 558" : "FAIL 558") << "\n";
}
