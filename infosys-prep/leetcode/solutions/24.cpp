// LC 24 Swap Nodes in Pairs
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
    ListNode* swapPairs(ListNode* head) {
        ListNode dummy(0, head);
        ListNode* prev = &dummy;                 // node before the current pair
        while (prev->next && prev->next->next) {
            ListNode* a = prev->next;
            ListNode* b = a->next;
            a->next = b->next;                   // a now points past the pair
            b->next = a;                         // b before a
            prev->next = b;                      // link previous part to b
            prev = a;                            // a is the tail of this pair
        }
        return dummy.next;
    }
};
// ---- tests ----
ListNode* build(vector<int> v) { ListNode* h = nullptr; for (int i = v.size() - 1; i >= 0; i--) h = new ListNode(v[i], h); return h; }
vector<int> toVec(ListNode* h) { vector<int> v; for (; h; h = h->next) v.push_back(h->val); return v; }
int main() {
    bool ok = true; Solution s;
    ok &= toVec(s.swapPairs(build({1,2,3,4}))) == vector<int>({2,1,4,3});
    ok &= toVec(s.swapPairs(build({}))) == vector<int>({});
    ok &= toVec(s.swapPairs(build({1}))) == vector<int>({1});
    ok &= toVec(s.swapPairs(build({1,2,3}))) == vector<int>({2,1,3});
    cout << (ok ? "OK 24" : "FAIL 24") << endl;
}
