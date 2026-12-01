// LC 817 Linked List Components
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
    int numComponents(ListNode* head, vector<int>& nums) {
        unordered_set<int> in(nums.begin(), nums.end());
        int comps = 0;
        for (ListNode* cur = head; cur; cur = cur->next) {
            // a component ends at a node in the set whose next is missing or not in the set
            if (in.count(cur->val) && (!cur->next || !in.count(cur->next->val))) comps++;
        }
        return comps;
    }
};
// ---- tests ----
ListNode* build(vector<int> v) { ListNode d; ListNode* t = &d; for (int x : v) t = t->next = new ListNode(x); return d.next; }
int main() {
    bool ok = true;
    { vector<int> n{0,1,3}; ok &= Solution().numComponents(build({0,1,2,3}), n) == 2; }
    { vector<int> n{0,3,1,4}; ok &= Solution().numComponents(build({0,1,2,3,4}), n) == 2; }
    puts(ok ? "OK 817" : "FAIL 817");
}
