// LC 82 Remove Duplicates from Sorted List II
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
    ListNode* deleteDuplicates(ListNode* head) {
        ListNode dummy(0, head);
        ListNode* prev = &dummy;                  // last node known to be kept
        while (prev->next) {
            ListNode* cur = prev->next;
            if (cur->next && cur->next->val == cur->val) {
                int v = cur->val;
                while (cur && cur->val == v) cur = cur->next;  // skip the whole duplicate block
                prev->next = cur;
            } else {
                prev = cur;                       // value is unique, keep it
            }
        }
        return dummy.next;
    }
};
// ---- tests ----
ListNode* build(vector<int> v) { ListNode d; ListNode* t = &d; for (int x : v) t = t->next = new ListNode(x); return d.next; }
vector<int> toVec(ListNode* h) { vector<int> v; for (; h; h = h->next) v.push_back(h->val); return v; }
int main() {
    bool ok = true;
    ok &= toVec(Solution().deleteDuplicates(build({1,2,3,3,4,4,5}))) == vector<int>{1,2,5};
    ok &= toVec(Solution().deleteDuplicates(build({1,1,1,2,3}))) == vector<int>{2,3};
    mt19937 rng(21);
    for (int t = 0; t < 300 && ok; t++) { int n = rng() % 9; vector<int> a(n); for (auto& x : a) x = rng() % 5; sort(a.begin(), a.end());
        vector<int> e; for (int x : a) if (count(a.begin(), a.end(), x) == 1) e.push_back(x); ok &= toVec(Solution().deleteDuplicates(build(a))) == e; }
    puts(ok ? "OK 82" : "FAIL 82");
}
