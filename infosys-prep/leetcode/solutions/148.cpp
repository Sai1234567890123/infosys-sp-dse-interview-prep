// LC 148 Sort List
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
    ListNode* merge(ListNode* a, ListNode* b) {     // merge two sorted lists
        ListNode dummy; ListNode* t = &dummy;
        while (a && b) {
            if (a->val <= b->val) { t->next = a; a = a->next; }
            else { t->next = b; b = b->next; }
            t = t->next;
        }
        t->next = a ? a : b;
        return dummy.next;
    }
public:
    ListNode* sortList(ListNode* head) {
        if (!head || !head->next) return head;
        ListNode *slow = head, *fast = head->next;   // find the middle
        while (fast && fast->next) { slow = slow->next; fast = fast->next->next; }
        ListNode* second = slow->next;
        slow->next = nullptr;                        // split into two halves
        return merge(sortList(head), sortList(second));
    }
};
// ---- tests ----
ListNode* build(vector<int> v) { ListNode d; ListNode* t = &d; for (int x : v) t = t->next = new ListNode(x); return d.next; }
vector<int> toVec(ListNode* h) { vector<int> v; for (; h; h = h->next) v.push_back(h->val); return v; }
int main() {
    bool ok = true;
    ok &= toVec(Solution().sortList(build({4,2,1,3}))) == vector<int>{1,2,3,4};
    ok &= toVec(Solution().sortList(build({-1,5,3,4,0}))) == vector<int>{-1,0,3,4,5};
    ok &= toVec(Solution().sortList(build({}))).empty();
    mt19937 rng(28);
    for (int t = 0; t < 300 && ok; t++) { int n = rng() % 12; vector<int> a(n); for (auto& x : a) x = (int)(rng() % 11) - 5; auto e = a; sort(e.begin(), e.end()); ok &= toVec(Solution().sortList(build(a))) == e; }
    { vector<int> a(50000); for (auto& x : a) x = (int)(rng() % 200001) - 100000; auto e = a; sort(e.begin(), e.end()); ok &= toVec(Solution().sortList(build(a))) == e; }
    puts(ok ? "OK 148" : "FAIL 148");
}
