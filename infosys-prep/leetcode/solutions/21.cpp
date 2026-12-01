// LC 21 Merge Two Sorted Lists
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
    ListNode* mergeTwoLists(ListNode* list1, ListNode* list2) {
        ListNode dummy;                          // dummy head avoids special-casing the first node
        ListNode* tail = &dummy;
        while (list1 && list2) {
            if (list1->val <= list2->val) { tail->next = list1; list1 = list1->next; }
            else { tail->next = list2; list2 = list2->next; }
            tail = tail->next;
        }
        tail->next = list1 ? list1 : list2;      // attach whatever is left
        return dummy.next;
    }
};
// ---- tests ----
ListNode* make(const vector<int>& v) { ListNode* h = nullptr; for (int i = (int)v.size() - 1; i >= 0; i--) h = new ListNode(v[i], h); return h; }
vector<int> toVec(ListNode* h) { vector<int> v; for (; h; h = h->next) v.push_back(h->val); return v; }
int main() {
    bool ok = true;
    vector<vector<int>> a = {{1,2,4},{},{}}, b = {{1,3,4},{},{0}}, out = {{1,1,2,3,4,4},{},{0}};
    for (int i = 0; i < 3; i++) if (toVec(Solution().mergeTwoLists(make(a[i]), make(b[i]))) != out[i]) { ok = false; cout << "FAIL 21 ex" << i + 1 << "\n"; }
    if (ok) cout << "OK 21\n";
}
