// LC 2130 Maximum Twin Sum of a Linked List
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
    int pairSum(ListNode* head) {
        // find the middle with slow/fast pointers
        ListNode *slow = head, *fast = head;
        while (fast && fast->next) { slow = slow->next; fast = fast->next->next; }
        // reverse the second half
        ListNode* prev = nullptr;
        while (slow) { ListNode* nx = slow->next; slow->next = prev; prev = slow; slow = nx; }
        // walk both halves together: node i meets its twin n-1-i
        int best = 0;
        for (ListNode *a = head, *b = prev; b; a = a->next, b = b->next)
            best = max(best, a->val + b->val);
        return best;
    }
};
// ---- tests ----
ListNode* build(vector<int> v) { ListNode* h = nullptr; for (int i = v.size()-1; i >= 0; i--) h = new ListNode(v[i], h); return h; }
int main() {
    bool ok = true;
    auto chk = [&](vector<int> v, int e) { if (Solution().pairSum(build(v)) != e) ok = false, cout << "FAIL 2130 ex\n"; };
    chk({5,4,2,1}, 6); chk({4,2,2,3}, 7); chk({1,100000}, 100001);
    mt19937 rng(14);
    for (int t = 0; t < 300; t++) {
        int n = 2*(rng()%6+1); vector<int> v(n); for (auto& x : v) x = rng()%20+1;
        int e = 0; for (int i = 0; i < n/2; i++) e = max(e, v[i]+v[n-1-i]);
        if (Solution().pairSum(build(v)) != e) { ok = false; cout << "FAIL 2130 brute\n"; break; }
    }
    if (ok) cout << "OK 2130\n";
}
