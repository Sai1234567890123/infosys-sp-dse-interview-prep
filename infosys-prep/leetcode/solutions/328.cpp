// LC 328 Odd Even Linked List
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
    ListNode* oddEvenList(ListNode* head) {
        if (!head) return head;
        ListNode* odd = head;                   // tail of the odd chain
        ListNode* even = head->next;            // tail of the even chain
        ListNode* evenHead = even;              // remember where the even chain starts
        while (even && even->next) {
            odd->next = even->next;             // next odd node
            odd = odd->next;
            even->next = odd->next;             // next even node
            even = even->next;
        }
        odd->next = evenHead;                   // glue even chain after odd chain
        return head;
    }
};
// ---- tests ----
ListNode* build(const vector<int>& v) { ListNode d, *t = &d; for (int x : v) t = t->next = new ListNode(x); return d.next; }
vector<int> toVec(ListNode* h) { vector<int> v; for (; h; h = h->next) v.push_back(h->val); return v; }
int main() {
    bool ok = true;
    if (toVec(Solution().oddEvenList(build({1,2,3,4,5}))) != vector<int>{1,3,5,2,4}) { ok = false; cout << "FAIL 328 ex1\n"; }
    if (toVec(Solution().oddEvenList(build({2,1,3,5,6,4,7}))) != vector<int>{2,3,6,7,1,5,4}) { ok = false; cout << "FAIL 328 ex2\n"; }
    mt19937 rng(328);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 10; vector<int> v(n); for (auto& x : v) x = (int)(rng() % 21) - 10;
        vector<int> e; for (int i = 0; i < n; i += 2) e.push_back(v[i]); for (int i = 1; i < n; i += 2) e.push_back(v[i]);
        if (toVec(Solution().oddEvenList(build(v))) != e) { ok = false; cout << "FAIL 328 brute\n"; }
    }
    if (ok) cout << "OK 328\n";
}
