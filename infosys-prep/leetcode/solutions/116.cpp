// LC 116 Populating Next Right Pointers in Each Node
#include <bits/stdc++.h>
using namespace std;
class Node {
public:
    int val;
    Node* left;
    Node* right;
    Node* next;

    Node() : val(0), left(NULL), right(NULL), next(NULL) {}

    Node(int _val) : val(_val), left(NULL), right(NULL), next(NULL) {}

    Node(int _val, Node* _left, Node* _right, Node* _next)
        : val(_val), left(_left), right(_right), next(_next) {}
};
class Solution {
public:
    Node* connect(Node* root) {
        // walk level by level using the next pointers already set on the level above
        for (Node* level = root; level && level->left; level = level->left) {
            for (Node* cur = level; cur; cur = cur->next) {
                cur->left->next = cur->right;                       // siblings
                if (cur->next) cur->right->next = cur->next->left;  // across parents
            }
        }
        return root;
    }
};
// ---- tests ----
Node* build(const vector<int>& v) {   // level order, perfect tree
    if (v.empty()) return nullptr;
    vector<Node*> ns; for (int x : v) ns.push_back(new Node(x));
    for (size_t i = 0; i < ns.size(); i++) { if (2 * i + 1 < ns.size()) ns[i]->left = ns[2 * i + 1]; if (2 * i + 2 < ns.size()) ns[i]->right = ns[2 * i + 2]; }
    return ns[0];
}
string ser(Node* root) {   // follow next pointers level by level, '#' ends a level
    string s;
    for (Node* lv = root; lv; ) {
        Node* nextLv = nullptr;
        for (Node* c = lv; c; c = c->next) { s += to_string(c->val) + ","; if (!nextLv) nextLv = c->left ? c->left : c->right; }
        s += "#,"; lv = nextLv;
    }
    return s;
}
int main() {
    bool ok = true;
    if (ser(Solution().connect(build({1,2,3,4,5,6,7}))) != "1,#,2,3,#,4,5,6,7,#,") { ok = false; cout << "FAIL 116 ex1\n"; }
    if (Solution().connect(build({})) != nullptr) { ok = false; cout << "FAIL 116 ex2\n"; }
    if (ok) cout << "OK 116\n";
}
