// LC 2095 Delete the Middle Node of a Linked List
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
    ListNode* deleteMiddle(ListNode* head) {
        if (!head->next) return nullptr;        // single node: list becomes empty
        // fast starts two steps ahead, so slow stops just BEFORE the middle node (index n/2)
        ListNode *slow = head, *fast = head->next->next;
        while (fast && fast->next) { slow = slow->next; fast = fast->next->next; }
        slow->next = slow->next->next;          // unlink the middle node
        return head;
    }
};
// ---- tests ----
ListNode* build(const vector<int> &v) { ListNode d; ListNode *t = &d; for (int x : v) t = t->next = new ListNode(x); return d.next; }
vector<int> toVec(ListNode *h) { vector<int> v; for (; h; h = h->next) v.push_back(h->val); return v; }
int main() {
    bool ok = true; Solution s;
    if (toVec(s.deleteMiddle(build({1,3,4,7,1,2,6}))) != vector<int>{1,3,4,1,2,6}) ok = false;
    if (toVec(s.deleteMiddle(build({1,2,3,4}))) != vector<int>{1,2,4}) ok = false;
    if (toVec(s.deleteMiddle(build({2,1}))) != vector<int>{2}) ok = false;
    for (int n = 1; n <= 30 && ok; n++) {
        vector<int> v(n); iota(v.begin(), v.end(), 1); vector<int> e = v; e.erase(e.begin() + n / 2);
        if (toVec(s.deleteMiddle(build(v))) != e) ok = false;
    }
    puts(ok ? "OK 2095" : "FAIL 2095");
}
