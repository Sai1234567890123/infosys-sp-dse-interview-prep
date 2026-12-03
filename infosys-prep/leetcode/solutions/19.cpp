// LC 19 Remove Nth Node From End of List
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
    ListNode* removeNthFromEnd(ListNode* head, int n) {
        ListNode dummy(0, head);                  // handles removing the head
        ListNode *fast = &dummy, *slow = &dummy;
        for (int i = 0; i < n; i++) fast = fast->next;   // fast is n nodes ahead
        while (fast->next) { fast = fast->next; slow = slow->next; }
        slow->next = slow->next->next;            // slow is just before the target
        return dummy.next;
    }
};
// ---- tests ----
ListNode* build(vector<int> v) { ListNode d; ListNode* t = &d; for (int x : v) t = t->next = new ListNode(x); return d.next; }
vector<int> toVec(ListNode* h) { vector<int> v; for (; h; h = h->next) v.push_back(h->val); return v; }
int main() {
    bool ok = true;
    ok &= toVec(Solution().removeNthFromEnd(build({1,2,3,4,5}), 2)) == vector<int>{1,2,3,5};
    ok &= toVec(Solution().removeNthFromEnd(build({1}), 1)).empty();
    ok &= toVec(Solution().removeNthFromEnd(build({1,2}), 1)) == vector<int>{1};
    ok &= toVec(Solution().removeNthFromEnd(build({1,2}), 2)) == vector<int>{2};
    puts(ok ? "OK 19" : "FAIL 19");
}
