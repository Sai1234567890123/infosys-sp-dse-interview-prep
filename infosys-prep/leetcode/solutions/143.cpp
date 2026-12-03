// LC 143 Reorder List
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
    void reorderList(ListNode* head) {
        if (!head || !head->next) return;
        // 1) find the middle (slow ends at the end of the first half)
        ListNode *slow = head, *fast = head;
        while (fast->next && fast->next->next) { slow = slow->next; fast = fast->next->next; }
        // 2) cut and reverse the second half
        ListNode *cur = slow->next, *prev = nullptr;
        slow->next = nullptr;
        while (cur) { ListNode* nx = cur->next; cur->next = prev; prev = cur; cur = nx; }
        // 3) weave the two halves together
        ListNode *a = head, *b = prev;
        while (b) {
            ListNode *an = a->next, *bn = b->next;
            a->next = b; b->next = an;
            a = an; b = bn;
        }
    }
};
// ---- tests ----
ListNode* build(const vector<int>& v) { ListNode d; ListNode* t = &d; for (int x : v) { t->next = new ListNode(x); t = t->next; } return d.next; }
vector<int> toVec(ListNode* h) { vector<int> v; while (h) { v.push_back(h->val); h = h->next; } return v; }
int main() {
    bool ok = true;
    { ListNode* h = build({1,2,3,4}); Solution().reorderList(h); ok &= toVec(h) == vector<int>({1,4,2,3}); }
    { ListNode* h = build({1,2,3,4,5}); Solution().reorderList(h); ok &= toVec(h) == vector<int>({1,5,2,4,3}); }
    if (!ok) { cout << "FAIL 143 examples\n"; return 0; }
    mt19937 rng(17);
    for (int it = 0; it < 400; it++) {
        int n = 1 + rng() % 12; vector<int> v(n); for (auto &x : v) x = 1 + rng() % 1000;
        vector<int> exp; int l = 0, r = n - 1;
        while (l <= r) { exp.push_back(v[l++]); if (l <= r) exp.push_back(v[r--]); }
        ListNode* h = build(v); Solution().reorderList(h);
        if (toVec(h) != exp) { cout << "FAIL 143 brute\n"; return 0; }
    }
    cout << "OK 143\n";
}
