// LC 3217 Delete Nodes From Linked List Present in Array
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
    ListNode* modifiedList(vector<int>& nums, ListNode* head) {
        unordered_set<int> del(nums.begin(), nums.end());
        ListNode dummy(0, head);                   // dummy handles deleting the head
        ListNode* prev = &dummy;
        while (prev->next) {
            if (del.count(prev->next->val)) prev->next = prev->next->next;  // skip node
            else prev = prev->next;
        }
        return dummy.next;
    }
};
// ---- tests ----
ListNode* build(vector<int> v) { ListNode d; ListNode* t = &d; for (int x : v) t = t->next = new ListNode(x); return d.next; }
vector<int> toVec(ListNode* h) { vector<int> v; for (; h; h = h->next) v.push_back(h->val); return v; }
int main() {
    bool ok = true;
    { vector<int> n{1,2,3}; ok &= toVec(Solution().modifiedList(n, build({1,2,3,4,5}))) == vector<int>{4,5}; }
    { vector<int> n{1}; ok &= toVec(Solution().modifiedList(n, build({1,2,1,2,1,2}))) == vector<int>{2,2,2}; }
    { vector<int> n{5}; ok &= toVec(Solution().modifiedList(n, build({1,2,3,4}))) == vector<int>{1,2,3,4}; }
    puts(ok ? "OK 3217" : "FAIL 3217");
}
