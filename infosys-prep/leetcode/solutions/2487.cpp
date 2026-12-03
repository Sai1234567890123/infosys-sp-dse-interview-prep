// LC 2487 Remove Nodes From Linked List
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
    ListNode* reverseList(ListNode* h) {
        ListNode* prev = nullptr;
        while (h) { ListNode* nx = h->next; h->next = prev; prev = h; h = nx; }
        return prev;
    }
public:
    ListNode* removeNodes(ListNode* head) {
        // Reversed, the rule becomes: keep a node only if it is >= every node before it.
        head = reverseList(head);
        ListNode* cur = head;
        while (cur->next) {
            if (cur->next->val < cur->val) cur->next = cur->next->next;   // smaller than running max: drop
            else cur = cur->next;                                       // new running max
        }
        return reverseList(head);
    }
};
// ---- tests ----
ListNode* build(const vector<int>& v) { ListNode d; ListNode* t = &d; for (int x : v) { t->next = new ListNode(x); t = t->next; } return d.next; }
vector<int> toVec(ListNode* h) { vector<int> v; for (; h; h = h->next) v.push_back(h->val); return v; }
int main() {
    bool ok = true;
    if (toVec(Solution().removeNodes(build({5,2,13,3,8}))) != vector<int>{13,8}) { ok = false; cout << "FAIL 2487 ex1\n"; }
    if (toVec(Solution().removeNodes(build({1,1,1,1}))) != vector<int>{1,1,1,1}) { ok = false; cout << "FAIL 2487 ex2\n"; }
    mt19937 rng(13);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 10 + 1; vector<int> a(n); for (auto& x : a) x = rng() % 6 + 1;
        vector<int> exp; for (int i = 0; i < n; i++) { bool keep = true; for (int j = i + 1; j < n; j++) if (a[j] > a[i]) keep = false; if (keep) exp.push_back(a[i]); }
        if (toVec(Solution().removeNodes(build(a))) != exp) { ok = false; cout << "FAIL 2487 brute\n"; }
    }
    if (ok) cout << "OK 2487\n";
}
