// LC 147 Insertion Sort List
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
    ListNode* insertionSortList(ListNode* head) {
        ListNode dummy(INT_MIN);                 // head of the sorted list
        ListNode* tail = &dummy;                 // last node of the sorted list
        while (head) {
            ListNode* cur = head;
            head = head->next;                   // detach cur from the unsorted part
            if (tail->val <= cur->val) {         // fast path: belongs at the end (keeps sorted input O(n))
                tail->next = cur; tail = cur; cur->next = nullptr;
                continue;
            }
            ListNode* p = &dummy;
            while (p->next && p->next->val <= cur->val) p = p->next;  // find insert position
            cur->next = p->next;
            p->next = cur;
        }
        return dummy.next;
    }
};
// ---- tests ----
ListNode* build(const vector<int>& v) { ListNode d; ListNode* t = &d; for (int x : v) { t->next = new ListNode(x); t = t->next; } return d.next; }
vector<int> toVec(ListNode* h) { vector<int> v; for (; h; h = h->next) v.push_back(h->val); return v; }
int main() {
    bool ok = true;
    auto chk = [&](vector<int> v, vector<int> exp) {
        vector<int> got = toVec(Solution().insertionSortList(build(v)));
        if (got != exp) { ok = false; cout << "FAIL 147\n"; }
    };
    chk({4,2,1,3}, {1,2,3,4});
    chk({-1,5,3,4,0}, {-1,0,3,4,5});
    mt19937 rng(67);
    for (int it = 0; it < 500; it++) {
        int n = 1 + rng() % 12; vector<int> v(n);
        for (auto& x : v) x = (int)(rng() % 11) - 5;
        vector<int> s = v; sort(s.begin(), s.end());
        chk(v, s);
    }
    cout << (ok ? "OK 147" : "FAIL 147") << "\n";
}
