// LC 1669 Merge In Between Linked Lists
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
    ListNode* mergeInBetween(ListNode* list1, int a, int b, ListNode* list2) {
        ListNode* before = list1;                     // node a-1 (a >= 1, so it exists)
        for (int i = 0; i < a - 1; i++) before = before->next;
        ListNode* after = before;                     // node b+1 (b < n-1, so it exists)
        for (int i = a - 1; i <= b; i++) after = after->next;
        ListNode* tail2 = list2;
        while (tail2->next) tail2 = tail2->next;
        before->next = list2;                         // splice list2 in
        tail2->next = after;
        return list1;
    }
};
// ---- tests ----
ListNode* build(const vector<int>& v) {
    ListNode* h = nullptr;
    for (int i = (int)v.size() - 1; i >= 0; i--) h = new ListNode(v[i], h);
    return h;
}
vector<int> toVec(ListNode* h) { vector<int> v; for (; h; h = h->next) v.push_back(h->val); return v; }
int main() {
    bool good = true;
    auto check = [&](vector<int> l1, int a, int b, vector<int> l2, vector<int> exp) {
        auto got = toVec(Solution().mergeInBetween(build(l1), a, b, build(l2)));
        if (got != exp) { good = false; printf("FAIL 1669\n"); }
    };
    check({10,1,13,6,9,5}, 3, 4, {1000000,1000001,1000002}, {10,1,13,1000000,1000001,1000002,5});
    check({0,1,2,3,4,5,6}, 2, 5, {1000000,1000001,1000002,1000003,1000004}, {0,1,1000000,1000001,1000002,1000003,1000004,6});
    if (good) puts("OK 1669");
}
