// LC 429 N-ary Tree Level Order Traversal
#include <bits/stdc++.h>
using namespace std;
class Node {
public:
    int val;
    vector<Node*> children;

    Node() {}

    Node(int _val) {
        val = _val;
    }

    Node(int _val, vector<Node*> _children) {
        val = _val;
        children = _children;
    }
};
class Solution {
public:
    vector<vector<int>> levelOrder(Node* root) {
        vector<vector<int>> res;
        if (!root) return res;
        queue<Node*> q; q.push(root);
        while (!q.empty()) {
            vector<int> level;
            for (int sz = q.size(); sz > 0; sz--) {   // one level per outer iteration
                Node* u = q.front(); q.pop();
                level.push_back(u->val);
                for (Node* c : u->children) q.push(c);   // all children, in order
            }
            res.push_back(level);
        }
        return res;
    }
};
// ---- tests ----
const int NUL = INT_MIN;
Node* build(vector<int> v) {   // LeetCode n-ary format: root, null, then each node's children followed by null
    if (v.empty()) return nullptr;
    Node* root = new Node(v[0]); queue<Node*> q; q.push(root); size_t i = 2;
    while (!q.empty() && i < v.size()) { Node* u = q.front(); q.pop();
        while (i < v.size() && v[i] != NUL) { Node* c = new Node(v[i++]); u->children.push_back(c); q.push(c); }
        i++; }
    return root;
}
int main() {
    bool ok = true;
    auto chk = [&](vector<int> v, vector<vector<int>> exp) { if (Solution().levelOrder(build(v)) != exp) { ok = false; puts("FAIL 429"); } };
    chk({1,NUL,3,2,4,NUL,5,6}, {{1},{3,2,4},{5,6}});
    chk({1,NUL,2,3,4,5,NUL,NUL,6,7,NUL,8,NUL,9,10,NUL,NUL,11,NUL,12,NUL,13,NUL,NUL,14}, {{1},{2,3,4,5},{6,7,8,9,10},{11,12,13},{14}});
    chk({}, {});
    if (ok) puts("OK 429");
}
