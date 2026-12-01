// LC 138 Copy List with Random Pointer
#include <bits/stdc++.h>
using namespace std;
class Node {
public:
    int val;
    Node* next;
    Node* random;
    
    Node(int _val) {
        val = _val;
        next = NULL;
        random = NULL;
    }
};
class Solution {
public:
    Node* copyRandomList(Node* head) {
        if (!head) return nullptr;
        // 1. weave copies in: A -> A' -> B -> B' -> ...
        for (Node* cur = head; cur; cur = cur->next->next) {
            Node* c = new Node(cur->val);
            c->next = cur->next;
            cur->next = c;
        }
        // 2. copy of X sits right after X, so X'.random = X.random->next
        for (Node* cur = head; cur; cur = cur->next->next)
            if (cur->random) cur->next->random = cur->random->next;
        // 3. unweave the two lists
        Node* newHead = head->next;
        for (Node* cur = head; cur; cur = cur->next) {
            Node* c = cur->next;
            cur->next = c->next;
            c->next = c->next ? c->next->next : nullptr;
        }
        return newHead;
    }
};
// ---- tests ----
const int NUL = INT_MIN;
Node* build(vector<pair<int,int>> v) {
    vector<Node*> nd; for (auto& p : v) nd.push_back(new Node(p.first));
    for (size_t i = 0; i + 1 < nd.size(); i++) nd[i]->next = nd[i + 1];
    for (size_t i = 0; i < nd.size(); i++) if (v[i].second != NUL) nd[i]->random = nd[v[i].second];
    return nd.empty() ? nullptr : nd[0];
}
vector<pair<int,int>> ser(Node* h) {
    vector<Node*> nd; for (Node* c = h; c; c = c->next) nd.push_back(c);
    vector<pair<int,int>> r;
    for (Node* c : nd) { int idx = NUL; for (size_t j = 0; j < nd.size(); j++) if (nd[j] == c->random) idx = j; r.push_back({c->val, idx}); }
    return r;
}
int main() {
    bool ok = true;
    auto chk = [&](vector<pair<int,int>> v) {
        Node* h = build(v);
        vector<Node*> orig; for (Node* c = h; c; c = c->next) orig.push_back(c);
        Node* cp = Solution().copyRandomList(h);
        bool good = ser(cp) == v && ser(h) == v;    // copy matches and original restored
        for (Node* c = cp; c; c = c->next) for (Node* o : orig) if (c == o || c->random == o) good = false;  // no shared nodes
        if (!good) { ok = false; printf("FAIL 138 size %zu\n", v.size()); }
    };
    chk({{7,NUL},{13,0},{11,4},{10,2},{1,0}}); chk({{1,1},{2,1}}); chk({{3,NUL},{3,0},{3,NUL}}); chk({});
    if (ok) puts("OK 138");
}
