// LC 430 Flatten a Multilevel Doubly Linked List
#include <bits/stdc++.h>
using namespace std;
// Definition for a Node (as on LeetCode).
class Node {
public:
    int val;
    Node* prev;
    Node* next;
    Node* child;
};
class Solution {
public:
    Node* flatten(Node* head) {
        // Walk the list once. When a node has a child, splice the child list in between
        // the node and its next; the walk then continues into the spliced-in nodes, so deeper
        // children get handled the same way later.
        for (Node* cur = head; cur; cur = cur->next) {
            if (!cur->child) continue;
            Node* child = cur->child;
            Node* tail = child;
            while (tail->next) tail = tail->next;   // last node of the child level
            tail->next = cur->next;                  // child tail -> old next
            if (cur->next) cur->next->prev = tail;
            cur->next = child;                       // cur -> child head
            child->prev = cur;
            cur->child = nullptr;                    // children must be cleared
        }
        return head;
    }
};
// ---- tests ----
const int NUL = INT_MIN;
// build from LeetCode serialization: levels separated by null; k nulls before a level = child of k-th node above
Node* build(const vector<int>& a) {
    Node* head = nullptr; vector<Node*> prevLevel; size_t i = 0;
    while (i < a.size()) {
        int skip = 0;
        if (head) { while (i < a.size() && a[i] == NUL) { skip++; i++; } }
        vector<Node*> level;
        while (i < a.size() && a[i] != NUL) {
            Node* nd = new Node{a[i], nullptr, nullptr, nullptr};
            if (!level.empty()) { level.back()->next = nd; nd->prev = level.back(); }
            level.push_back(nd); i++;
        }
        if (level.empty()) break;
        if (!head) head = level[0]; else prevLevel[skip]->child = level[0];
        prevLevel = level;
        if (i < a.size()) i++;      // the null that ends this level
    }
    return head;
}
bool verify(Node* h, const vector<int>& exp) {
    vector<int> got; Node* last = nullptr;
    for (Node* c = h; c; c = c->next) {
        if (c->child || c->prev != last) return false;
        got.push_back(c->val); last = c;
    }
    return got == exp;
}
mt19937 rng(430);
int counter = 1;
Node* genLevel(int depth, vector<int>& pre) {   // random level; pre = expected flattened order
    int len = 1 + rng() % 4; Node* head = nullptr; Node* last = nullptr;
    for (int k = 0; k < len; k++) {
        Node* nd = new Node{counter++, last, nullptr, nullptr};
        if (last) last->next = nd; else head = nd;
        last = nd; pre.push_back(nd->val);
        if (depth > 0 && rng() % 3 == 0) nd->child = genLevel(depth - 1, pre);
    }
    return head;
}
int main() {
    bool ok = true;
    if (!verify(Solution().flatten(build({1,2,3,4,5,6,NUL,NUL,NUL,7,8,9,10,NUL,NUL,11,12})), {1,2,3,7,8,11,12,9,10,4,5,6})) { ok = false; cout << "ex1 failed\n"; }
    if (!verify(Solution().flatten(build({1,2,NUL,3})), {1,3,2})) { ok = false; cout << "ex2 failed\n"; }
    if (!verify(Solution().flatten(build({})), {})) { ok = false; cout << "ex3 failed\n"; }
    for (int it = 0; it < 500 && ok; it++) {
        counter = 1; vector<int> pre; Node* h = genLevel(3, pre);
        if (!verify(Solution().flatten(h), pre)) { ok = false; cout << "brute failed\n"; }
    }
    cout << (ok ? "OK 430" : "FAIL 430") << "\n";
}
