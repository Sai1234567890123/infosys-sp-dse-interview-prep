// LC 92 Reverse Linked List II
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
    ListNode* reverseBetween(ListNode* head, int left, int right) {
        ListNode dummy(0, head);
        ListNode* before = &dummy;
        for (int i = 1; i < left; i++) before = before->next;   // node at position left-1
        ListNode* cur = before->next;                            // stays the tail of the reversed part
        for (int i = 0; i < right - left; i++) {
            // move the node after cur to the front of the sublist (head insertion)
            ListNode* moved = cur->next;
            cur->next = moved->next;
            moved->next = before->next;
            before->next = moved;
        }
        return dummy.next;
    }
};
// ---- tests ----
ListNode* build(const vector<int>& v) { ListNode* h = nullptr; for (int i = (int)v.size() - 1; i >= 0; i--) h = new ListNode(v[i], h); return h; }
vector<int> toVec(ListNode* h) { vector<int> v; for (; h; h = h->next) v.push_back(h->val); return v; }
int main() {
    bool ok = true;
    if (toVec(Solution().reverseBetween(build({1,2,3,4,5}), 2, 4)) != vector<int>{1,4,3,2,5}) { ok = false; cout << "FAIL 92 ex1\n"; }
    if (toVec(Solution().reverseBetween(build({5}), 1, 1)) != vector<int>{5}) { ok = false; cout << "FAIL 92 ex2\n"; }
    mt19937 rng(11);
    for (int it = 0; it < 400 && ok; it++) {
        int n = rng() % 10 + 1, l = rng() % n + 1, r = l + rng() % (n - l + 1); vector<int> v(n); for (auto& x : v) x = rng() % 100;
        vector<int> e = v; reverse(e.begin() + l - 1, e.begin() + r);
        if (toVec(Solution().reverseBetween(build(v), l, r)) != e) { ok = false; cout << "FAIL 92 brute\n"; }
    }
    if (ok) cout << "OK 92\n";
}
