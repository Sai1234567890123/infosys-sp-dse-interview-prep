// LC 86 Partition List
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
    ListNode* partition(ListNode* head, int x) {
        ListNode lessHead, geHead;                // two dummy heads
        ListNode *less = &lessHead, *ge = &geHead;
        for (ListNode* cur = head; cur; cur = cur->next) {
            if (cur->val < x) less = less->next = cur;   // append keeps relative order
            else ge = ge->next = cur;
        }
        ge->next = nullptr;                       // cut old links to avoid a cycle
        less->next = geHead.next;                 // join the two lists
        return lessHead.next;
    }
};
// ---- tests ----
ListNode* build(vector<int> v) { ListNode d; ListNode* t = &d; for (int x : v) t = t->next = new ListNode(x); return d.next; }
vector<int> toVec(ListNode* h) { vector<int> v; for (; h; h = h->next) v.push_back(h->val); return v; }
int main() {
    bool ok = true;
    ok &= toVec(Solution().partition(build({1,4,3,2,5,2}), 3)) == vector<int>{1,2,2,4,3,5};
    ok &= toVec(Solution().partition(build({2,1}), 2)) == vector<int>{1,2};
    mt19937 rng(22);
    for (int t = 0; t < 300 && ok; t++) { int n = rng() % 9, x = (int)(rng() % 7) - 3; vector<int> a(n); for (auto& v : a) v = (int)(rng() % 7) - 3;
        vector<int> e; for (int v : a) if (v < x) e.push_back(v); for (int v : a) if (v >= x) e.push_back(v); ok &= toVec(Solution().partition(build(a), x)) == e; }
    puts(ok ? "OK 86" : "FAIL 86");
}
