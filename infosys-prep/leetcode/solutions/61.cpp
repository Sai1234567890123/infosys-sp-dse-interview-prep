// LC 61 Rotate List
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
    ListNode* rotateRight(ListNode* head, int k) {
        if (!head) return head;
        int len = 1;
        ListNode* tail = head;
        while (tail->next) { tail = tail->next; len++; }
        k %= len;                                 // k can be 2e9: only k mod len matters
        if (k == 0) return head;
        ListNode* newTail = head;                 // new tail is node len-k-1 (0-based)
        for (int i = 0; i < len - k - 1; i++) newTail = newTail->next;
        ListNode* newHead = newTail->next;
        newTail->next = nullptr;
        tail->next = head;                        // old tail joins the old head
        return newHead;
    }
};
// ---- tests ----
ListNode* build(vector<int> v) { ListNode d; ListNode* t = &d; for (int x : v) t = t->next = new ListNode(x); return d.next; }
vector<int> toVec(ListNode* h) { vector<int> v; for (; h; h = h->next) v.push_back(h->val); return v; }
int main() {
    bool ok = true;
    ok &= toVec(Solution().rotateRight(build({1,2,3,4,5}), 2)) == vector<int>{4,5,1,2,3};
    ok &= toVec(Solution().rotateRight(build({0,1,2}), 4)) == vector<int>{2,0,1};
    ok &= toVec(Solution().rotateRight(build({}), 3)).empty();
    mt19937 rng(20);
    for (int t = 0; t < 300 && ok; t++) { int n = 1 + rng() % 7, k = rng() % 20; vector<int> a(n); iota(a.begin(), a.end(), 0);
        vector<int> e(n); for (int i = 0; i < n; i++) e[(i + k) % n] = a[i]; ok &= toVec(Solution().rotateRight(build(a), k)) == e; }
    puts(ok ? "OK 61" : "FAIL 61");
}
