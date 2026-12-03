// LC 1721 Swapping Nodes in a Linked List
#include <bits/stdc++.h>
using namespace std;
struct ListNode {
    int val;
    ListNode *next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode *next) : val(x), next(next) {}
};
class Solution {
public:
    ListNode* swapNodes(ListNode* head, int k) {
        ListNode *first = head;
        for (int i = 1; i < k; i++) first = first->next;   // k-th node from the start
        // move 'second' from head and a runner from 'first' together; when the runner
        // reaches the last node, 'second' is the k-th node from the end
        ListNode *second = head, *runner = first;
        while (runner->next) { runner = runner->next; second = second->next; }
        swap(first->val, second->val);                     // swapping values is enough
        return head;
    }
};
// ---- tests ----
ListNode* build(const vector<int> &v) { ListNode d; ListNode *t = &d; for (int x : v) t = t->next = new ListNode(x); return d.next; }
vector<int> toVec(ListNode *h) { vector<int> v; for (; h; h = h->next) v.push_back(h->val); return v; }
int main() {
    bool ok = true; Solution s;
    if (toVec(s.swapNodes(build({1,2,3,4,5}), 2)) != vector<int>{1,4,3,2,5}) ok = false;
    if (toVec(s.swapNodes(build({7,9,6,6,7,8,3,0,9,5}), 5)) != vector<int>{7,9,6,6,8,7,3,0,9,5}) ok = false;
    mt19937 rng(31);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 10 + 1, k = rng() % n + 1; vector<int> v(n); for (auto &x : v) x = rng() % 101;
        vector<int> e = v; swap(e[k - 1], e[n - k]);
        if (toVec(s.swapNodes(build(v), k)) != e) ok = false;
    }
    puts(ok ? "OK 1721" : "FAIL 1721");
}
