// LC 237 Delete Node in a Linked List
#include <bits/stdc++.h>
using namespace std;
struct ListNode {
    int val;
    ListNode *next;
    ListNode(int x) : val(x), next(NULL) {}
};
class Solution {
public:
    void deleteNode(ListNode* node) {
        // we cannot reach the previous node, so become the next node instead
        node->val = node->next->val;      // copy the successor's value
        node->next = node->next->next;    // and unlink the successor
    }
};
// ---- tests ----
ListNode* build(const vector<int>& v) { ListNode d(0), *t = &d; for (int x : v) t = t->next = new ListNode(x); return d.next; }
vector<int> toVec(ListNode* h) { vector<int> v; for (; h; h = h->next) v.push_back(h->val); return v; }
int main() {
    bool ok = true;
    vector<vector<int>> in = {{4,5,1,9},{4,5,1,9}}; vector<int> del = {5, 1};
    vector<vector<int>> out = {{4,1,9},{4,5,9}};
    for (int i = 0; i < 2; i++) {
        ListNode* h = build(in[i]); ListNode* p = h; while (p->val != del[i]) p = p->next;
        Solution().deleteNode(p);
        if (toVec(h) != out[i]) { ok = false; cout << "FAIL 237 ex" << i + 1 << "\n"; }
    }
    mt19937 rng(237);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 8 + 2; vector<int> v(n); iota(v.begin(), v.end(), -3); shuffle(v.begin(), v.end(), rng);
        int k = rng() % (n - 1);                      // not the tail
        ListNode* h = build(v); ListNode* p = h; for (int i = 0; i < k; i++) p = p->next;
        Solution().deleteNode(p);
        vector<int> e = v; e.erase(e.begin() + k);
        if (toVec(h) != e) { ok = false; cout << "FAIL 237 brute\n"; }
    }
    if (ok) cout << "OK 237\n";
}
