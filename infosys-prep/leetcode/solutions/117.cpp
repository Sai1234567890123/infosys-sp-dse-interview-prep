// LC 117 Populating Next Right Pointers in Each Node II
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
        Node* level = root;
        while (level) {
            Node dummy(0);          // dummy head of the next level's linked list
            Node* tail = &dummy;
            for (Node* cur = level; cur; cur = cur->next) {   // walk the current level via next
                if (cur->left)  { tail->next = cur->left;  tail = tail->next; }
                if (cur->right) { tail->next = cur->right; tail = tail->next; }
            }
            level = dummy.next;     // first node of the next level
        }
        return root;
    }
};
// ---- tests ----
Node* build(const vector<string>& v) {   // LeetCode level-order with "null"
    if (v.empty() || v[0] == "null") return nullptr;
    Node* root = new Node(stoi(v[0])); queue<Node*> q; q.push(root); size_t i = 1;
    while (!q.empty() && i < v.size()) {
        Node* c = q.front(); q.pop();
        if (i < v.size() && v[i] != "null") { c->left = new Node(stoi(v[i])); q.push(c->left); } i++;
        if (i < v.size() && v[i] != "null") { c->right = new Node(stoi(v[i])); q.push(c->right); } i++;
    }
    return root;
}
string ser(Node* root) {
    string s;
    for (Node* lv = root; lv; ) {
        Node* nextLv = nullptr;
        for (Node* c = lv; c; c = c->next) { s += to_string(c->val) + ","; if (!nextLv) nextLv = c->left ? c->left : c->right; }
        s += "#,"; lv = nextLv;
    }
    return s;
}
string expectBFS(Node* root) {   // reference: plain BFS by levels
    string s; if (!root) return s; vector<Node*> lv{root};
    while (!lv.empty()) { vector<Node*> nx; for (auto c : lv) { s += to_string(c->val) + ","; if (c->left) nx.push_back(c->left); if (c->right) nx.push_back(c->right); } s += "#,"; lv = nx; }
    return s;
}
int main() {
    bool ok = true;
    if (ser(Solution().connect(build({"1","2","3","4","5","null","7"}))) != "1,#,2,3,#,4,5,7,#,") { ok = false; cout << "FAIL 117 ex1\n"; }
    if (Solution().connect(build({})) != nullptr) { ok = false; cout << "FAIL 117 ex2\n"; }
    mt19937 rng(19);
    for (int t = 0; t < 300; t++) {
        int n = rng() % 20; vector<string> v; for (int i = 0; i < n; i++) v.push_back(rng() % 3 == 0 ? "null" : to_string(i));
        Node* a = build(v); string e = expectBFS(a);
        if (ser(Solution().connect(a)) != e) { ok = false; cout << "FAIL 117 rand\n"; break; }
    }
    if (ok) cout << "OK 117\n";
}
